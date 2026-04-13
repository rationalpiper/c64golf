# Architecture — C64 Golf Game

## Overview

A Leaderboard-inspired golf game for the C64 Ultimate. The screen uses AFLI display mode with a layered hybrid rendering approach: pre-rendered sky panoramas from REU + real-time polygon ground at 48MHz + bitmap-stamped trees + gameplay sprites.

## Display Modes

| Context | Mode | Reason |
|---------|------|--------|
| Gameplay view | AFLI (320x200, 2 colors per 8x1 strip) | CPU and sprites free for game logic |
| Tee shot beauty view | AFLI (pre-rendered at build time) | Maximum quality, stored in REU |
| Title screen, scorecard | NUFLIX or AFLI (v2 may add NUFLIX) | Static screens, no sprites needed |
| UI elements | Multicolor where needed | 4 colors per cell for icons/indicators |

NUFLIX produces near-photographic quality but consumes 100% CPU and all 8 sprites. Only usable for static screens with no game elements. Deferred to v2.

## Render Pipeline Per Shot (48MHz)

```
1. DMA-fetch sky panorama slice from REU (column-offset by facing direction)
2. Render ground polygons via painter's algorithm (back-to-front)
   - Each terrain type has specific fill pattern + color pair
3. For each tree (back-to-front by projected depth):
   a. Project world position through perspective transform -> screen X, Y
   b. Screen Y determines distance -> select appropriate stamp size
   c. DMA-fetch stamp bitmap data from REU
   d. Masked blit onto AFLI bitmap (only write "on" pixels)
4. Composite flowers/small vegetation stamps
5. Position gameplay sprites for current phase
6. Display static AFLI frame
```

## Trees and Vegetation

Trees are **bitmap stamps** -- pre-drawn pixel art composited into the AFLI bitmap during the render pass. NOT sprites.

**Stamp library (stored in REU):**

| Distance Band | Size | Detail |
|--------------|------|--------|
| Far (horizon) | ~8x12px | Silhouette |
| Mid-far | ~16x24px | Basic shape with trunk |
| Mid | ~24x32px | Branch detail |
| Near | ~32x48px | Full detail with dithering |
| Foreground | ~48x64px | Maximum detail |

Multiply by tree types x biome variants = 24-40 stamps, a few KB total in REU.

Distant horizon trees are baked into the sky panorama art (zero runtime cost).

## Sprite Budget

No sprites used for trees. All 8 dedicated to gameplay:

| Phase | Golfer | Ball | Flag | Cursor | Other | Free |
|-------|--------|------|------|--------|-------|------|
| Aiming | 0 (baked) | 0 (baked) | 1 | 1 | 1 | 5 |
| Swing (pre-contact) | 6 | 0 (baked) | 0 (baked) | 0 | 0 | 2 |
| Swing (post-contact) | 6 | 1 | 0 (baked) | 0 | 0 | 1 |
| Ball flight | 0 (baked) | 1 | 0-1 | 0 | 0 | 6-7 |
| View transition | 0 | 0 | 0 | 0 | 0 | 8 |

Golfer uses 6 sprites during swing (matching Leaderboard's proven approach): 2 per color layer (upper + lower body stacked vertically for shirt/hat, trousers, arms/club). ~24x42 pixel figure. Ball flight: static scene, ball sprite arcs across frozen bitmap, scene redraws at landing.

## Ground Polygon Texturing

Polygons use Oscar64's fill patterns for terrain differentiation:

| Terrain | Color Pair | Pattern | Effect |
|---------|-----------|---------|--------|
| Fairway | Light green + dark green | Light dither | Grass texture |
| Rough | Dark green + black | Dense dither | Heavy vegetation |
| Bunker | Tan + dark brown | Medium dither | Sandy texture |
| Water | Blue + dark blue | Horizontal stripe | Ripple effect |
| Green | Bright green + green | Fine dither | Manicured surface |

Simple light/shadow: sun direction selects lighter or darker pattern variant per polygon.

## Water Features

- Water polygons: horizontal stripe dithering (ripple look)
- Bridges: rectangular polygons drawn on top of water via painter's algorithm
- Tree reflections: deferred to v2 (inverted darker polygon shapes under water dither)

## AFLI Asset Pipeline

```
AI generates sky panorama PNG
  -> retropixels -m fli -h input.png (Node.js CLI)
    -> raw .afli data (8 x 1024 screen RAM + 8000 bitmap)
      -> reu_packer packs into REU image
        -> C64U DMA-fetches at runtime
```

retropixels: `npm install -g retropixels`. Fully scriptable, no GUI.

Tee shot views also go through this pipeline at build time (~17KB per hole).

## Oscar64 Libraries

| Library | Header | Purpose |
|---------|--------|---------|
| VIC-II access | `<c64/vic.h>` | Screen colors, sprite registers, raster sync |
| Memory mapping | `<c64/memmap.h>` | Bank switching, memory layout |
| 3D math | `<gfx/vector3d.h>` | Vector3, Matrix4, perspective projection |
| Bitmap drawing | `<gfx/bitmap.h>` | Hires bitmap, line drawing, polygon fill |
| Console I/O | `<conio.h>` | Text output |
| Fixed-point math | `<fixmath.h>` | lmuldiv16s for perspective divide |
| REU access | `<c64/reu.h>` | REU DMA helper functions |

**Known bug:** `mat4_make_view` is broken in Oscar64 v1.32.271. Use manual view matrix construction (see polygon_test.c `build_view_matrix()`).

## Key Technical Details

**Turbo Mode:** `*(volatile char*)0xD031 = 15;` (48MHz) / `= 0;` (1MHz). Must disable before timing-sensitive I/O.

**REU DMA:** $DF00-$DF0A registers. Stash=$90, Fetch=$91 at $DF01. 24-bit REU addressing ($DF04-$DF06).

**AFLI wrapper (needed for Phase 2):** Oscar64's bitmap.h targets standard hires. AFLI requires intercepting bitmap writes to also update the correct screen RAM bank (y & 7). This wrapper is an identified gap -- must be built in Phase 2.

**Perspective Projection:**
1. Build view matrix with manual `build_view_matrix()` helper (not `mat4_make_view`)
2. Build projection matrix with `mat4_make_perspective`
3. Project each vertex with `vec3_project`
4. Sort polygons by depth (painter's algorithm)
5. Fill with `bm_polygon_fill` using terrain-specific patterns

**CIA Timer (cycle counting):** Use cascaded CIA1 timers (Timer A underflow counted by Timer B) for 32-bit measurement of longer render spans.

## Phase 1 Test Programs

Phase 1 validated foundations with 4 standalone .prg files:
- **hello_test.c** -- Toolchain validation (Oscar64 compile + basic VIC-II)
- **polygon_test.c** -- 3D math + polygon rendering (vector3d.h + bitmap.h)
- **turbo_test.c** -- 48MHz performance measurement (CIA timer comparison)
- **reu_test.c** -- REU DMA stash/fetch with multi-bank verification
