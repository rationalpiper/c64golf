# C64 Golf Game — Rendering Architecture Reference

*A technical design document capturing the hybrid rendering approach for the C64U golf game project.*

**Created:** April 2026  
**Status:** Design Phase; feasibility proofs underway

---

## Overview

This document describes the layered rendering architecture for a Leaderboard-inspired golf game targeting the C64 Ultimate (C64U). The approach was derived by studying how the original Leaderboard worked technically and identifying how the C64U's unique capabilities (16MB REU, 48MHz turbo CPU) allow a fundamentally better solution.

---

## Feasibility Evidence and Current Risk Register

Recent local testing and prior project review changed the risk profile:

- **Oscar64 is available locally:** the workspace now has Oscar64 v1.32.271 under `.tools/oscar64/oscar64/bin/oscar64.exe`, and the current proof programs compile to PRG files.
- **Direct REU access is no longer speculative:** `C:\Users\marco\Desktop\C64u-Projects\c64uos-simplified` currently uses Oscar64 without GEOS, with `src/geos.h` and `src/geos_shim.c` acting as no-op compatibility shims. Its active `src/helper_reu_spool.c` writes the REU registers at `$DF00-$DF0A` directly, using command `$90` for STASH and `$91` for FETCH.
- **That REU path has hardware evidence:** the simplified C64U OS project records hardware-passing REU detect, round-trip, speed, IRQ, and screen-swap tests, including repeated 9KB screen swaps. This makes the golf project's REU use a known-good pattern to port and retest, not an unknown research item.
- **ReadyOS is useful large-scale REU prior art:** `https://github.com/ReadyOS-C64/ReadyOs` is a REU-first environment that recommends 16MB REU, keeps app state in REU banks, and uses a resident memory-map contract for fast suspend/resume. Its cc65 code is not directly portable to Oscar64, but its architecture validates the idea of treating the REU as a banked working store rather than just occasional bulk storage.
- **ReadyOS confirms the same REU register model:** its `src/lib/reu_mgr_dma.c` uses `$DF01-$DF08` directly with `$90` STASH and `$91` FETCH, while `src/shim/reu.s` documents `$DF00-$DF0A`, 256 banks, SWAP `$92`, and VERIFY `$93`.
- **ReadyOS suggests better golf tests:** it stashes/fetches a large fixed RAM window (`$1000-$C5FF`, `$B600` bytes) and protects the contract with verification scripts. C64 Golf should add a similar "large-window DMA" test for AFLI frame restore and a host-side memory-map verifier before the renderer grows.
- **Ultimate 64 is the real v1 target:** the 48MHz `$D031` turbo assumption points at Ultimate 64 specifically. The 1541 Ultimate II+ can provide REU-style expansion in some setups, but it does not make a stock C64 CPU run the 48MHz render strategy. If the renderer depends on turbo, v1 should be treated as Ultimate 64-first.
- **AFLI remains the main technical risk:** the display IRQ, FLI bug handling, 8 screen-bank color mapping, sprite coexistence, and AFLI-aware polygon/stamp writes still need hardware proof.
- **The AFLI output layer is not just a trivial wrapper:** it must update bitmap bytes and the correct per-raster screen/color data while respecting the two-colors-per-8x1 constraint. The proof should start with simple fills, then polygons, then stamps.
- **Sky memory and DMA timing need validation:** the current sky plan is plausible, but the exact AFLI panorama storage format, column wrapping, and top-80-row fetch cost should be measured before finalizing the REU layout.

The near-term feasibility plan lives in `docs/feasibility_test_plan.md`.

---

## How Leaderboard Golf Rendered Its Courses

Understanding the original is essential context.

### The World Model

Leaderboard stored approximately **30 reusable polygon shapes** ("islands") in memory. Each hole was built by arranging up to 7 of these polygons in different configurations, with the rest of the course assumed to be flat water. This tile-reuse system was necessary because the entire game — 4 courses, 72 holes, all polygon data, golfer animation, and the 10KB multicolor bitmap display buffer — had to fit in **64KB simultaneously**.

### Real-Time Polygon Rendering

Leaderboard did **not** use pre-stored screens. After every shot, it computed the new 3D perspective mathematically from the ball's landing position and facing direction — rendering from **any arbitrary position and angle**. The visible redraw animation (polygons drawing on screen) was the actual computation happening in real time at 1MHz.

### The Key Constraint

Every polygon was expensive — roughly 7 polygons took 3–4 visible seconds to render on the 1MHz 6510. The sparse, minimalist look of the course was a **direct consequence of the polygon budget**, not a design choice.

### Display Mode

Leaderboard used **multicolor bitmap mode**: 160×200 effective pixels, 4 colors per 8×8 cell, consuming 10KB of RAM. Character mode was not suitable due to the irregular shapes of the polygons.

---

## Our Architecture: Layered Hybrid Rendering

Rather than choosing between pre-stored screens or real-time rendering, we split the screen into two independent layers, each solved with the optimal technique.

```
┌─────────────────────────────────────────────────────────┐
│                    FULL SCREEN (320×200)                 │
├─────────────────────────────────────────────────────────┤
│   TOP ~80 ROWS: SKY LAYER                                │
│   Source: Pre-rendered panorama strip, fetched from REU  │
│   Technique: Column-offset slice from wide panorama      │
│   Changes with: Facing direction only (not position)     │
├─────────────────────────────────────────────────────────┤
│   BOTTOM ~120 ROWS: GROUND LAYER                         │
│   Source: Real-time polygon rendering at 48MHz           │
│   Technique: 3D perspective projection, more polygons    │
│   Changes with: Ball position and facing direction       │
├─────────────────────────────────────────────────────────┤
│   SPRITE LAYER (overlaid on both)                        │
│   Golfer, ball, flag, cursor, wind indicator             │
└─────────────────────────────────────────────────────────┘
```

---

## Layer 1: Sky — Panorama Strip from REU

### Key Insight

The sky does **not change based on ball position** — only based on **facing direction**. This makes it ideal for a pre-rendered panoramic approach.

### How It Works

1. One wide sky panorama bitmap is stored per course in the REU (one per weather/time variant: sunny, overcast, dusk, etc.)
2. The panorama is rendered offline at full AFLI quality — sky gradients, cloud detail, atmospheric color
3. When the player rotates their aim direction, the game calculates a **column offset** into the panorama strip
4. That slice is DMA-fetched from REU into the top portion of the display bitmap

### Memory Estimates

- Sky panorama at 360° coverage: approximately 3–5KB of bitmap data per variant
- REU can store dozens of sky variants (sunny, cloudy, dusk, dawn, overcast)
- DMA fetch time: milliseconds — effectively instant

### Aiming Rotation

As the player moves the aim cursor left/right, the sky panorama scrolls smoothly by shifting the column offset. This gives the impression of a fully rendered 3D world rotating around the player with zero computation cost.

---

## Layer 2: Ground — Real-Time Polygon Rendering at Turbo Speed

### Key Insight

The 48MHz turbo CPU provides approximately **48× more compute budget** than the original C64. Leaderboard could afford ~7 simple polygons. We can afford **50–100+ polygons** and still render effectively instantly (sub-second, no visible drawing).

### Course World Model

Unlike Leaderboard's flat water + islands model, we can represent:

- Fairway zones (multiple polygon shapes)
- Rough areas
- Water hazards (with horizontal stripe dithering)
- Sand bunkers
- Green with contour detail
- Bridges (simple rectangular polygons atop water)
- Directional markers and yardage indicators

All polygons are stored in the REU. The active hole's polygon data is fetched into 64KB at hole load time.

### Render Pipeline Per Shot

*Revised: Updated to reflect bitmap stamp trees and terrain-specific fill patterns.*

```
1. Ball lands at new position
2. DMA-fetch sky panorama slice from REU (column-offset based on facing direction)
3. Calculate 3D perspective matrix from (x, y, facing_angle)
4. Project all ground polygons through perspective transform
5. Sort polygons back-to-front (painter's algorithm)
6. Fill each polygon with terrain-specific fill pattern (fairway dither, rough dither, etc.)
7. For each tree in hole data (back-to-front):
   a. Project world position through perspective transform
   b. Select distance-band stamp (far/mid-far/mid/near/foreground)
   c. DMA-fetch stamp from REU stamp library
   d. Masked blit onto bitmap (write only "on" pixels)
8. Composite flowers/small vegetation stamps (same technique)
9. Position gameplay sprites (golfer, ball, flag, cursor as needed for current phase)
10. Display static AFLI frame
```

At 48MHz, steps 2–8 complete in a fraction of a second — no visible redraw.

### Display Mode: AFLI (Gameplay) / NUFLIX (Static Screens Only)

*Revised: Clarified that AFLI is the gameplay mode; NUFLIX is reserved for non-interactive screens.*

Both layers are rendered into a single **AFLI (Advanced FLI)** bitmap during gameplay:

- **Resolution:** 320×200 (full hires, no pixel doubling)
- **Color capability:** 2 colors per 8×1 pixel strip (vs. Leaderboard's 4 colors per 8×8 block)
- **Memory required:** ~16KB (8KB bitmap + 8×1000 bytes screen RAM)
- **Effect:** Per-raster-line color changes enable sky gradients, terrain shading, and smooth horizon transitions
- **Key advantage:** all 8 sprites remain available for gameplay elements; CPU budget must still be measured around the AFLI display IRQ

**NUFLIX** (near-photographic quality) is used only for static screens (title, scorecard, beauty shots) where no gameplay occurs — it consumes 100% CPU and all 8 sprites during display.

**Multicolor bitmap** may be used for specific UI elements where 4 colors per cell matters more than resolution.

The FLI bug (leftmost ~24 pixels show garbage) is hidden behind the UI panel on the left side of the screen.

---

## Trees and Vegetation — Bitmap Stamps

*Revised: Trees are now bitmap stamps composited into the AFLI bitmap, NOT billboard sprites. The original billboard sprite approach has been removed entirely for v1. This eliminates the need for sprite multiplexer assembly code, raster IRQ scheduling for trees, and conflicts between AFLI FLI raster timing and a sprite multiplexer.*

### The Problem

Trees, bushes, and plants cannot be represented as ground polygons — they are vertical objects with complex silhouettes. A dedicated 3D geometry approach for foliage would be prohibitively expensive.

### The Solution: Pre-Drawn Bitmap Stamps

Every tree or plant exists as a **3D world coordinate** in the hole data, just like any polygon vertex. During the per-shot render pass at 48MHz, trees are composited directly into the AFLI bitmap as pre-drawn pixel art images ("stamps").

The rendering pipeline for each tree:

1. Project the tree's world (x, y) position through the same perspective transform used for ground polygons
2. The resulting screen X and screen Y give exact placement on screen
3. Screen Y directly encodes distance — higher on screen = farther away → select appropriate distance-band stamp
4. DMA-fetch the stamp image from the REU stamp library
5. Masked blit the stamp onto the bitmap (only write "on" pixels, preserving the background behind transparent areas)

Trees are composited **after** ground polygons, sorted **back-to-front**, ensuring correct occlusion. This is simply an extension of the painter's algorithm already used for ground rendering.

### Distance-Band Stamp Library

The stamp library provides 4–5 size variants per tree type, selected based on the projected distance:

| Distance Band | Approximate Size | Description |
|---|---|---|
| Far | ~8×12 px | Simple silhouette, minimal detail |
| Mid-far | ~16×24 px | Recognizable tree shape |
| Mid | ~24×32 px | Clear tree with some internal detail |
| Near | ~32×48 px | Detailed tree with foliage texture |
| Foreground | ~48×64 px | Full detail, largest stamp |

Each size variant exists for multiple tree types (oak, pine, palm, etc.) and biome variants (green foliage for parkland, brown for autumn, etc.). The complete stamp library is stored in the REU and DMA-fetched as needed during the render pass.

### Advantages Over Billboard Sprites

| Aspect | Billboard Sprites (old) | Bitmap Stamps (current) |
|---|---|---|
| Sprite slots consumed | 20–50 per scene | **0** — all 8 sprites free for gameplay |
| Assembly code needed | Sprite multiplexer + IRQ scheduling | **None** — composited in C at 48MHz |
| AFLI compatibility | Complex — FLI raster vs multiplexer IRQ conflicts | **Perfect** — no raster timing issues |
| Visual quality | Limited to 24×21 sprite resolution | **Arbitrary size** — up to 48×64 or larger |
| Color capability | 3 colors + transparent (multicolor sprite) | **Full AFLI quality** — 2 colors per 8×1 strip |
| Trees per scene | ~50 max (multiplexer limit) | **Unlimited** — limited only by render time |
| Detail at close range | Blocky, limited by sprite pixel size | **Rich** — full bitmap resolution |

### Skyline Trees

Distant forest lines on the horizon are **baked directly into the sky panorama art** stored in the REU. No stamps required, no computation — and they are rendered at full AFLI quality with rich color gradients. This is the most visually impactful use of the technique and costs zero at runtime.

### Flowers and Low Vegetation

Small decorative plants use the same bitmap stamp technique with smaller stamp sizes (8×8 or similar). They are composited after trees in the render pass. Since they are rendered into the bitmap at full AFLI resolution, even small flowers can have good color detail.

### Memory Budget for Stamp Library

Each stamp is raw bitmap data plus a mask for transparency:
- Far stamp (8×12): ~24 bytes (bitmap + mask)
- Foreground stamp (48×64): ~768 bytes (bitmap + mask)
- Estimated 5 distance bands × 6 tree types × 6 biome variants = ~180 stamps
- Total library: ~50–100KB in REU — a small fraction of the 16MB available

---

## Sprite Budget State Machine

*Revised: No sprites are used for trees (trees are bitmap stamps). All 8 hardware sprites are dedicated exclusively to gameplay elements.*

### Core Insight

**Nothing needs to be a sprite unless it is moving.** The C64 sprite system exists to overlay animated objects on a static bitmap background. The moment an object is stationary, it is cheaper and often better-looking to bake it directly into the bitmap, freeing the sprite slot for something that actually needs it.

The game has four distinct phases with completely different sprite needs. The system transitions between these phases, reallocating the sprite budget to match exactly what is happening on screen.

Since trees are rendered as bitmap stamps (not sprites), all 8 hardware sprite slots are available for gameplay elements at all times — a dramatically simpler allocation than the original billboard sprite design.

### The Bake-and-Restore Technique

When an element transitions from moving to static:
1. Write it directly into the bitmap at its current position
2. Disable the sprite — slot is now free

When it needs to move again:
1. Restore the clean background behind it (DMA fetch from REU — the clean background is stored there)
2. Re-enable the sprite at the new position

The REU eliminates the traditional C64 problem of "where do I store the background I'm about to overwrite" — a clean copy of the background always lives in REU and can be restored in milliseconds.

---

### Phase 1: Aiming (Player Selecting Direction)

The golfer is standing still. The flag is animating. The player is rotating their aim cursor.

| Element | Approach | Sprites |
|---|---|---|
| Golfer (standing idle) | Baked into bitmap | 0 |
| Flag (animated, blowing) | Sprite | 1 |
| Aim cursor | Sprite | 1 |
| Wind/power indicator | Sprite | 1–2 |
| Ball (on ground) | Baked into bitmap | 0 |

**Total sprites used: 3–4. Free: 4–5.**

**Visual focus:** Course overview, aim direction, wind reading. Trees are part of the bitmap — always full quality.

---

### Phase 2: Swing Animation

The golfer is animating through the swing sequence using 6 hardware sprites (matching Leaderboard's proven 6-sprite approach). The flag can freeze — the player's eyes are on the golfer and power meter. The swing has two sub-phases:

**Sub-phase 2a: Pre-contact (frames 0–~20)**

| Element | Approach | Sprites |
|---|---|---|
| Golfer (animating, 6 parts) | 6 sprites (2 per color layer: shirt/hat, trousers, arms/club — upper + lower) | 6 |
| Flag (frozen mid-wave) | Baked into bitmap temporarily | 0 |
| Aim cursor | Removed | 0 |
| Ball (at address position) | Baked into bitmap | 0 |

**Total sprites used: 6. Free: 2.**

**Sub-phase 2b: Post-contact (frames ~20–39)**

| Element | Approach | Sprites |
|---|---|---|
| Golfer (animating, 6 parts) | 6 sprites (follow-through animation) | 6 |
| Ball (launched) | Sprite | 1 |
| Flag | Baked into bitmap | 0 |

**Total sprites used: 7. Free: 1.**

There is no "contact overlap" crisis — the ball launches from a freed sprite slot or uses one of the 2 remaining free sprites available during the pre-contact sub-phase.

**Visual focus:** Golfer animation is the entire focus. Rotoscoped swing is the star of this phase.

---

### Phase 3: Ball in Flight

*Revised: Static scene during ball flight. The ball sprite arcs across a frozen bitmap. Scene redraws from new position after ball lands. No camera tracking during flight.*

The golfer is frozen post-swing and baked into bitmap. The ball is the only moving element, arcing across the static scene.

| Element | Approach | Sprites |
|---|---|---|
| Ball | Sprite | 1 |
| Golfer (frozen, post-swing) | Baked into bitmap | 0 |
| Flag | Baked or single sprite | 0–1 |

**Total sprites used: 1–2. Free: 6–7.**

**Visual focus:** Ball flight across the static course bitmap. The ball shadow decision is deferred — could be a sprite (1 additional slot) or darkened bitmap pixels beneath the ball's projected ground position. Not committed for v1.

---

### Phase 4: View Transition (Between Shots)

Screen is fading or transitioning. The REU DMA fetch and polygon render are running. All sprites are freed. No visual elements need to be active during this phase.

| Element | Approach | Sprites |
|---|---|---|
| Everything | Sprites disabled | 0 |
| Background work | REU DMA + polygon render + stamp compositing | — |

---

### Sprite Budget Summary

| Phase | Golfer | Ball | Flag | Cursor | Other | Free |
|---|---|---|---|---|---|---|
| Aiming | 0 (baked) | 0 (baked) | 1 | 1 | 1 | 5 |
| Swing (pre-contact) | 6 | 0 (baked) | 0 (baked) | 0 | 0 | 2 |
| Swing (post-contact) | 6 | 1 | 0 (baked) | 0 | 0 | 1 |
| Ball flight | 0 (baked) | 1 | 0–1 | 0 | 0 | 6–7 |
| View transition | 0 | 0 | 0 | 0 | 0 | 8 |

The golfer uses 6 hardware sprites during the swing (matching Leaderboard's proven approach): 2 sprites per color layer (upper body + lower body stacked vertically for each of 3 colors). With trees as bitmap stamps, the sprite budget is dramatically simplified. No multiplexer needed. No raster IRQ conflicts with AFLI. Every sprite is a gameplay element with clear purpose.

---

## 3D Rendering in C — Why It's the Right Choice

### The Core Reason: Runs Once Per Shot, Not Per Frame

The 3D rendering pipeline does not need to maintain 50fps. It runs **once when the ball lands**, produces a static bitmap, then sits idle while the player aims and swings — potentially 30 seconds or more. Even if the render took a full second, no player would notice. This completely changes the performance calculus versus a frame-by-frame renderer.

### Oscar64 Already Ships the Math You Need

Oscar64 includes built-in libraries covering the entire 3D rendering stack:

```c
#include <gfx/vector3d.h>  // 3D vectors, transforms, perspective projection
#include <gfx/bitmap.h>    // Line drawing, polygon fill into hires bitmap
```

The library includes working examples of exactly what the golf renderer needs:

- **Rotating 3D wireframe** using 12.4 bit fixed-point math
- **Flat-shaded 3D function** with painter's algorithm, using floating point `<gfx/vector3d.h>`
- **Double-buffered 3D maze** renderer with smooth movement

The flat-shading + painter's algorithm example is essentially the golf course renderer. The painter's algorithm sorts polygons back-to-front by distance and fills them in order — exactly right for course geometry where fairway overlaps rough, bunker sits on fairway, water lies furthest back.

### Floating Point vs Fixed Point

At 1MHz original hardware, floating point 3D was unthinkably slow — hence Leaderboard used integer lookup tables. At 48MHz with Oscar64's optimizer, floating point is fully viable for a once-per-shot render. The Oscar64 author's own flat-shaded 3D demo uses floats.

If performance profiling ever shows a need for more speed, the fixed-point approach (12.4 format) is provided in the wireframe cube example as a drop-in alternative — no architectural changes required.

### What the Golf Renderer Looks Like in C

```c
#include <gfx/vector3d.h>
#include <gfx/bitmap.h>

// Runs once per shot at 48MHz turbo — timing is not critical
void render_course_view(int16_t cam_x, int16_t cam_y, int16_t facing_angle) {

    // 1. DMA-fetch sky panorama slice from REU
    uint16_t sky_column = facing_angle_to_column(facing_angle);
    reu_fetch_sky_slice(sky_column);

    // 2. Build view transform from camera position and angle
    Vector3D cam_pos = {cam_x, 0, cam_y};
    Matrix3D view_matrix;
    matrix_rotate_y(&view_matrix, facing_angle);
    matrix_translate(&view_matrix, &cam_pos);

    // 3. Project and collect all visible ground polygons
    for (int i = 0; i < hole_polygon_count; i++) {
        project_polygon(&polygons[i], &view_matrix, &projected[i]);
    }

    // 4. Painter's algorithm: sort back-to-front by depth
    sort_polygons_by_depth(projected, hole_polygon_count);

    // 5. Fill each polygon with terrain-specific fill pattern
    for (int i = 0; i < hole_polygon_count; i++) {
        if (projected[i].visible) {
            set_fill_pattern(terrain_fill[projected[i].terrain_type]);
            fill_polygon(&projected[i]);
        }
    }

    // 6. Composite tree stamps back-to-front
    sort_trees_by_depth(trees, tree_count, &view_matrix);
    for (int i = 0; i < tree_count; i++) {
        int sx, sy;
        project_point(&trees[i].world_pos, &view_matrix, &sx, &sy);
        uint8_t band = distance_to_band(trees[i].depth);
        reu_fetch_stamp(trees[i].type, band, stamp_buffer);
        masked_blit(stamp_buffer, sx, sy, stamp_width[band], stamp_height[band]);
    }

    // 7. Composite flower/vegetation stamps (same technique, smaller)
    for (int i = 0; i < vegetation_count; i++) {
        // ... same projection + masked blit pattern
    }
}
```

This is maintainable, debuggable C. The equivalent in assembly would be hundreds of lines of fragile code where a single sign error in the perspective divide takes days to find. The entire pipeline — sky fetch, polygon fill, tree stamp compositing — runs in C at 48MHz with no assembly required.

### The Full Rendering Toolkit — All Available for Free

| Component | Oscar64 Source | Notes |
|---|---|---|
| 3D vector math | `<gfx/vector3d.h>` | Dot product, cross product, normalize |
| Matrix transforms | `<gfx/vector3d.h>` | Rotation, translation, scale |
| Perspective projection | `<gfx/vector3d.h>` | Built in |
| Bitmap pixel plotting | `<gfx/bitmap.h>` | Hires 320×200 |
| Line drawing | `<gfx/bitmap.h>` | Polygon edge rasterization |
| Polygon fill | Painter's algo sample | Provided as working sample code |
| Fixed-point math | Wireframe cube sample | 12.4 format, 6502-optimized |
| Sin/cos lookup | Oscar64 runtime | Table-based, no floating point needed |

### The One Gap: AFLI Bitmap Output

Oscar64's `<gfx/bitmap.h>` targets standard hires bitmap mode. AFLI requires writing to 8 interleaved screen RAM banks in addition to the bitmap. This requires a thin output wrapper:

```c
// Standard hires write (what Oscar64 provides)
void plot_pixel(int x, int y, int color);

// AFLI wrapper — intercepts and also updates correct screen RAM bank
void afli_plot_pixel(int x, int y, int color) {
    // Write to bitmap as normal
    plot_pixel_to_bitmap(x, y, color & 1);
    
    // Update screen RAM bank for this raster line
    // Each of 8 banks covers every 8th row starting at row 0..7
    uint8_t bank = y & 7;
    uint16_t cell = (y / 8) * 40 + (x / 8);
    screen_ram[bank][cell] = build_color_nibbles(x, y, color);
}
```

Everything above this wrapper — all the 3D math, polygon projection, painter's algorithm, fill patterns, and stamp compositing — is completely unaware of the display format. The wrapper is small and isolated.

### Development Workflow Advantage

Oscar64 compiles and runs on desktop (Windows, Mac, Linux). The entire 3D rendering pipeline can be written and debugged on PC using standard C, with `printf` for intermediate values and visual output to a window. Only when the math is proven correct does it move to C64 target — at which point you swap the output layer from SDL/framebuffer to the AFLI wrapper. No assembly required anywhere in the 3D stack.

---

## REU Storage Layout for Golf

*Revised: Updated to reflect bitmap stamp library for trees, AFLI tee shots (not NUFLI), and stamp storage.*

```
REU BANK ALLOCATION (suggestion)
─────────────────────────────────────────────
Banks 0–3     (256KB)   Game engine, physics, UI code
Banks 4–7     (256KB)   Current hole polygon data + game state
Banks 8–15    (512KB)   Sky panoramas (all biomes + variants)
Banks 16–19   (256KB)   Tree/vegetation bitmap stamp library (~50-100KB actual)
Banks 20–24   (320KB)   Pre-rendered AFLI tee shots (18 holes × ~17KB = ~306KB)
Banks 25–47   (1.4MB)   Hole polygon data library (all courses)
Banks 48–79   (2MB)     Pre-rendered bonus screens (intro, scorecard, etc.)
Banks 80–127  (3MB)     Golfer animation frames, character sprites
Banks 128–191 (4MB)     Music, SID data, sound effects
Banks 192–255 (4MB)     Additional courses, expansion content
```

---

## Why Not Fully Pre-Rendered Screens?

This was considered. The math:

- AFLI screen = 16KB
- Quantizing a course to 10-yard grid × 8 facing directions ≈ 200–400 view positions
- 400 views × 16KB = ~6MB per hole — feasible for a few holes but balloons quickly across 18 holes and multiple courses

The hybrid approach is better:
- Sky from REU is **tiny** (3–5KB per panorama, direction-only lookup)
- Ground rendered in real time has **infinite position resolution** (no quantization artifacts)
- Turbo CPU makes real-time ground rendering fast enough that pre-rendering is unnecessary

The exception: the **tee shot view** for each hole is fully pre-rendered at AFLI quality (~17KB per hole) since it is always from a fixed position and angle. The PC-side build pipeline renders the full scene (unlimited trees, full detail) → AI-generated sky panorama → retropixels converts to AFLI → stored in REU. 18 holes × ~17KB = ~306KB. This gives the first impression of each hole maximum visual impact with unlimited scene complexity, since it's just pixels — not runtime rendering.

*Note: NUFLIX (near-photographic quality, ~32KB per screen) is a v2 upgrade option for tee shots. NUFLIX consumes 100% CPU and all 8 sprites during display, so it cannot be used during gameplay. For v1, AFLI tee shots provide excellent quality without the pipeline complexity of NUFLIX Studio.*

---

## Comparison: Leaderboard vs. Our Approach

| Aspect | Leaderboard (1986) | Our Game (C64U) |
|---|---|---|
| Display mode | Multicolor bitmap (160×200) | AFLI (320×200) |
| Sky rendering | Computed from polygons | Pre-rendered panorama from REU |
| Ground rendering | Real-time, ~7 polygons, visible redraw | Real-time, 50–100+ polygons, instant |
| Rendering language | 6502 assembly | C via Oscar64 `<gfx/vector3d.h>` |
| Color per sky cell | 4 per 8×8 block | 2 per 8×1 strip (richer gradients) |
| Course complexity | Islands in flat water only | Fairway, rough, bunkers, trees, contours |
| Aiming rotation | Redraw entire screen | Scroll sky panorama + redraw ground |
| Tee shot view | Computed same as all others | AFLI pre-rendered at build time, max quality (NUFLIX v2 option) |
| Memory constraint | Everything in 64KB simultaneously | Ground in 64KB; sky/assets in 16MB REU |
| Development workflow | On-hardware only | Debug on PC, deploy to C64 |

---

## Render Frame Budget (PAL, 50Hz)

One frame = 312 raster lines × 63 cycles = ~19,656 cycles at 1MHz.  
At 48MHz turbo: equivalent of ~943,488 cycles per frame for non-display computation.

| Task | Estimated Cycles (48MHz) | Notes |
|---|---|---|
| Perspective matrix calculation | ~5,000 | Per shot, not per frame |
| 50-polygon projection + fill | ~200,000 | Per shot, not per frame |
| Tree stamp compositing (20–40 trees) | ~100,000 | Per shot, not per frame |
| Sky column DMA fetch | ~15,000 | Per aim update |
| Sprite positioning (gameplay only) | ~500 | Per frame during aiming (3 sprites max); ~1000 during swing (6–7 sprites) |
| Physics / ball flight calc | ~50,000 | Per shot |

Ground rendering and tree stamp compositing happen **once per shot**, not per frame. During aiming, only the sky panorama offset changes and a few gameplay sprites are repositioned — extremely cheap at 50Hz. No sprite multiplexer overhead since trees are in the bitmap.

---

## Procedural Course Generation

### The Key Decision: No Real Courses

Using real golf courses would require licensed survey data, accurate geo data conversion, and ongoing IP concerns. More importantly, real courses don't need to be fun — they need to be accurate. A procedural generator inverts this: courses are designed from the ground up to be interesting, playable, and visually varied. The generator is a creative tool, not a data pipeline.

This also eliminates what would otherwise be the hardest part of the project: obtaining accurate 3D geometry for real-world locations and converting it to polygons.

---

### What a Golf Hole Is Algorithmically

A hole is surprisingly compact to parameterize. The full geometry of any hole can be described by roughly 20–30 values:

```
Hole parameters:
  seed            — deterministic random seed (same seed → same hole always)
  par             — 3, 4, or 5
  length_yards    — drives tee/green separation distance
  dogleg_angle    — how much the fairway bends (0 = straight)
  dogleg_position — where along the hole the bend occurs (0.0–1.0)
  fairway_width   — narrow/medium/wide
  green_size      — small/medium/large
  green_shape     — circular/oval/kidney
  hazards[]       — list of: type (water/bunker), position, size
  tree_density    — sparse/moderate/dense
  elevation       — flat/gentle/hilly (green above/below tee)
  biome           — links/parkland/desert/mountain/coastal
```

From these parameters, the generator derives:

1. **Tee position** — world origin (0, 0)
2. **Fairway corridor** — a Bézier curve from tee to green defined by the dogleg parameters, sampled into polygon vertices
3. **Rough polygon** — wider envelope around the fairway corridor
4. **Water / bunker polygons** — placed at parameterized positions along the corridor
5. **Green polygon** — shape placed at the end of the corridor
6. **Tree world coordinates** — scattered outside the fairway using the seed, respecting density parameter
7. **Hole metadata** — par, yardage, handicap rating

---

### Deterministic Seeded Generation

The generator uses a seeded pseudo-random number generator (PRNG). Given the same seed, it always produces identical output. This means:

- A "course" is just a list of 18 seeds + a biome parameter
- Courses can be named and shared between players by sharing the seed list
- Development and testing use fixed seeds for reproducibility
- New courses can be generated infinitely by trying new seed values

A complete 18-hole course is represented by under 200 bytes of data (18 × ~10 bytes of seeds and parameters). The generator expands this into the full polygon binary at build time.

---

### The Generator as a PC-Side Build Tool

The generator runs entirely on the PC during the build pipeline. The C64 never runs it — it only consumes the pre-generated binary output.

```
BUILD PIPELINE
──────────────────────────────────────────────────────
course_data.json          →  generator.py / generator.c
(seeds + parameters)             ↓
                          hole_01.bin  (polygon vertices,
                          hole_02.bin   tree positions,
                          ...           green boundary,
                          hole_18.bin   hole metadata)
                                 ↓
                          pack_reu.py
                                 ↓
                          game_reu.bin  (full 16MB REU image)
                                 ↓
                          USB → C64 Ultimate hardware
```

The generator can be written in Python for rapid development, or in C to share math routines with the C64 renderer itself. A shared fixed-point math library used by both the generator and the on-device renderer guarantees that the polygon data the C64 loads is exactly what the generator intended.

---

### The Visual Course Editor

Since generation is parameterized, a visual editor is natural. The editor shows the overhead 2D layout of the generated hole and allows:

- Dragging the dogleg control point to reshape the fairway
- Clicking to add/remove/move hazards
- Adjusting fairway width and green size with sliders
- Previewing tree placement
- Previewing what the 3D perspective would look like from the tee

The editor outputs the same JSON parameter format, which feeds back into the generator. No manual polygon drawing required — the generator handles all the geometry derivation.

---

### Biomes and Visual Atmosphere

The biome parameter controls both the sky panorama selection from the REU and the color palette assigned to each terrain type:

| Biome | Sky Panorama | Fairway Color | Rough Color | Water | Bunker |
|---|---|---|---|---|---|
| Parkland | Blue sky, clouds | Rich green | Dark green | Blue | Tan |
| Links | Overcast, horizon | Yellow-green | Brown | Blue-grey | White |
| Desert | Bright blue | Pale green | Orange-tan | N/A | Red sand |
| Coastal | Ocean horizon | Green | Dark | Deep blue | White |
| Mountain | Peak panorama | Green | Pine | Blue | Grey |
| Autumn | Hazy sky | Orange-brown | Red-brown | Black | Tan |

Each biome has its own pre-rendered sky panorama stored in the REU. Switching biome between courses gives completely different visual atmospheres with no additional rendering cost — just a different DMA fetch at hole load time.

---

### Why This Is Better Than Real Courses

| Concern | Real Courses | Generated Courses |
|---|---|---|
| Data source | Licensed survey data required | Parameterized, no licensing |
| Accuracy | Must match reality | Designed to be fun |
| Variety | Fixed — only as many as licensed | Infinite |
| Visual style | Constrained by real geography | Full creative freedom |
| Hazard placement | Fixed | Tuned for gameplay balance |
| Build pipeline | Complex geo data conversion | Simple parameter expansion |
| Fantasy settings | Impossible | Mountain, coastal, desert, etc. |

---

### Open Question: Procedural vs. Hand-Crafted

The generator and the visual editor are complementary. Some holes may be fully procedurally generated from seeds. Others may be hand-crafted in the editor for tournament or story modes. The binary output format is identical either way — the C64 renderer cannot tell the difference.

A practical approach: use the generator to create candidate holes, curate the best ones through the editor, and ship a fixed set of 18 × N courses with named seeds for reproducibility.

---

## Tools for Asset Creation

| Asset Type | Tool |
|---|---|
| Sky panoramas | AI-generated PNG → retropixels CLI (`retropixels -m fli -h input.png`) → AFLI |
| Course generator | Python or C — PC-side build tool, outputs polygon binary |
| Visual course editor | Custom PC tool — overhead 2D view, parameter sliders |
| Tee shot AFLI screens | PC renderer → retropixels → one per hole, pre-rendered from tee position |
| Tree/vegetation stamps | Pixel art (Aseprite or similar), multiple distance bands per tree type |
| Golfer sprites | SpritePad, rotoscoped from video reference |
| Music | GoatTracker (multi-SID) |
| AFLI conversion | retropixels (Node.js CLI, `npm install -g retropixels`) — fully scriptable |

## Code Libraries Used

| Library | Source | Purpose |
|---|---|---|
| `<gfx/vector3d.h>` | Oscar64 built-in | 3D vectors, matrix transforms, perspective projection |
| `<gfx/bitmap.h>` | Oscar64 built-in | Hires bitmap drawing, line rasterization |
| Painter's algo sample | Oscar64 samples | Flat-shaded polygon rendering reference |
| Wireframe cube sample | Oscar64 samples | 12.4 fixed-point 3D math reference |
| NineShadesOfGrey | Oscar64 built-in | Fill patterns for terrain differentiation |
| AFLI output wrapper | Custom | Intercepts bitmap writes, updates FLI screen RAM banks, and enforces AFLI color constraints |
| Stamp compositing | Custom (C) | Masked blit of tree/vegetation stamps onto AFLI bitmap |
| REU DMA routines | Custom Oscar64 C, optional asm later | Direct `$DF00-$DF0A` sequence based on the hardware-tested `c64uos-simplified` helper; golf-specific proof still required |
| retropixels | Node.js CLI (npm) | Converts PNG images to AFLI format for asset pipeline |

---

## Graphics Mode Strategy

*New section: Clarifies which display modes are used where.*

### AFLI for Gameplay (v1 Primary Mode)

All gameplay rendering uses **AFLI (Advanced FLI)** — 320×200 hires, 2 colors per 8×1 pixel strip. This is the only mode used during active gameplay because:

- CPU budget is expected to remain practical for game logic, but the AFLI IRQ cost must be measured on hardware
- All 8 hardware sprites remain available for gameplay elements
- Rich color gradients for sky and terrain
- Compatible with bitmap stamp compositing for trees

### NUFLIX for Static Screens Only (v1)

**NUFLIX** (near-photographic quality) is used exclusively for screens where no gameplay occurs:

- Title screen
- Scorecard display
- Hole flyover/beauty views (if included)

NUFLIX consumes 100% CPU and all 8 hardware sprites during display. It cannot be used during gameplay. NUFLIX Studio (GUI-only tool, semi-automatable via file-watcher) is the current state-of-the-art converter.

### Multicolor Bitmap for UI Elements

Where 4 colors per cell matters more than resolution (e.g., info panels, status displays), multicolor bitmap mode may be used for specific screen regions.

### NUFLI/NUFLIX Tee Shots — Deferred to v2

The original design called for NUFLI-quality tee shot screens. This is deferred to v2 due to pipeline complexity. For v1, tee shots use **AFLI pre-rendered at build time** via retropixels, which provides excellent quality with a fully scriptable pipeline.

---

## Ground Polygon Texturing

*New section: Terrain differentiation through fill patterns.*

### Fill Pattern System

Ground polygons use Oscar64's built-in fill patterns (`NineShadesOfGrey` and custom patterns) to visually differentiate terrain types and create light/shadow effects. Each terrain type has a characteristic color pair and dither pattern:

| Terrain Type | Color Pair | Fill Pattern | Visual Effect |
|---|---|---|---|
| Fairway | Light green + dark green | Light dither | Smooth, well-maintained grass |
| Rough | Dark green + black | Dense dither | Thick, unkempt grass |
| Bunker | Tan + dark brown | Medium dither | Sandy texture |
| Water | Blue + dark blue | Horizontal stripes | Ripple/reflection effect |
| Green | Bright green + green | Fine dither | Manicured putting surface |
| Cart path | Grey + dark grey | Solid fill | Hard surface |

### Light and Shadow

A simple directional lighting model enhances depth perception:

- A sun direction vector is defined per hole (based on time of day / biome)
- Each polygon's facing direction is compared against the sun direction
- Sun-facing polygons use the lighter fill pattern variant
- Away-facing polygons use the darker variant
- This provides subtle but effective 3D shading with zero additional polygon cost

### Integration with Painter's Algorithm

Fill patterns are applied during the polygon fill step of the painter's algorithm. Each polygon carries a `terrain_type` field that selects the appropriate pattern before the scanline fill routine runs. The AFLI wrapper handles converting fill pattern colors into the correct screen RAM bank entries.

---

## Water Features

*New section: Water rendering and related structures.*

### Water Polygons

Water hazards use **horizontal stripe dithering** (blue + dark blue) which naturally evokes a ripple/reflection look. This is achieved using Oscar64's fill pattern system with a custom horizontal stripe pattern.

### Bridges

Bridges are rendered as simple rectangular polygons drawn on top of water via the painter's algorithm. A bridge adds 4–6 extra polygons to the scene (deck surface + optional railings/shadows). Since bridges are opaque polygons drawn after water, the painter's algorithm handles occlusion naturally.

### Tree Reflections in Water

Tree reflections (inverted, darker stamp images rendered before the water dither overlay) are **deferred to v1 enhancement or v2**. The technique is straightforward — render inverted tree stamps at the water surface Y position with darkened colors, then composite the water dither on top — but adds complexity to the render pipeline ordering.

---

## Ball Flight Camera

*New section: Decided — static camera during ball flight.*

The ball flight uses a **static scene** approach:

1. After the swing, the course bitmap remains frozen as rendered
2. The ball sprite arcs across the static bitmap following the physics trajectory
3. After the ball lands, the scene redraws from the new ball position

**No camera tracking during flight.** This dramatically simplifies the implementation:
- No per-frame re-rendering of the course
- No sky panorama scrolling during flight
- Ball arc is purely sprite movement over a static background
- Scene redraw occurs once after landing (same pipeline as any other shot)

This matches the behavior of the original Leaderboard Golf and is natural for the genre.

---

## AFLI Asset Pipeline

*New section: Build pipeline for converting images to AFLI format.*

### retropixels — The Core Conversion Tool

**retropixels** is a Node.js CLI tool (`npm install -g retropixels`) that converts standard PNG images to C64 graphics formats including AFLI. It is fully scriptable with no GUI required.

Basic usage:
```bash
retropixels -m fli -h input.png     # Convert to AFLI (hires FLI)
```

### Output Format

Raw AFLI output consists of:
- 8 × 1024 bytes screen RAM (8 banks, one per raster line offset)
- 8000 bytes bitmap data
- Total: ~16KB per full-screen AFLI image

### Pipeline for Sky Panoramas

```
1. AI generates wide sky panorama PNG (e.g., 1920×200 for 360° coverage)
2. retropixels converts to AFLI format
3. reu_packer slices panorama into column-offset chunks and packs into REU image
```

### Pipeline for Tee Shot Screens

```
1. PC-side renderer draws full course scene from tee position
   (unlimited polygon detail, full tree stamps, perfect quality)
2. AI-generated sky panorama composited into top portion
3. retropixels converts combined 320×200 PNG to AFLI
4. reu_packer stores in REU tee shot bank (~17KB per hole)
```

### Fallback Options

retropixels was last maintained January 2024 but is stable — AFLI is a well-defined format. If quality issues arise:
1. **Option 1:** Tune retropixels parameters (dithering algorithm, color palette)
2. **Option 2:** Use Multipaint for manual touch-up of converted images
3. **Option 3:** Write custom Python AFLI converter with project-specific optimizations

---

## Open Design Questions

*Updated: Several questions from the original list have been resolved during the planning session. Resolved questions are noted below the active list.*

### Active Questions

1. **Aiming UI during rotation:** Does the ground redraw on every aim direction change, or only on shot completion? Real-time ground redraw during aiming would be impressive but needs CPU budget analysis. (Sky panorama scrolls during aiming — decided. Ground redraw frequency is still open.)

2. **Green rendering:** Putting requires slope visualization. Does the green use the same polygon system, or a dedicated height-map renderer?

3. **Weather variation:** Single sky panorama per round, or dynamic switching (clouds moving) between holes?

4. **FLI bug mitigation:** UI panel on left edge (Leaderboard style), or raster-split that section to solid color?

5. **Golfer idle animation:** When the golfer is baked into the bitmap during aiming, does he animate at all (breathing, fidgeting)? Even a subtle idle animation would require the sprite to remain active and costs 6 sprite slots.

6. **Flag animation fidelity:** The flag blowing in the wind during aiming is a nice visual touch. How many frames of animation, and does wind speed/direction affect the animation rate?

7. **Course generation language:** Python for rapid iteration vs. C to share math with the C64 renderer. Shared fixed-point math library would guarantee polygon data consistency between generator and renderer.

8. **Biome count:** How many distinct biomes ship with v1? Each requires a unique sky panorama and terrain color palette. More biomes = more REU storage for panoramas vs. more courses.

9. **Procedural vs. curated balance:** Are all 18 holes on a course generated from seeds, or are some hand-crafted in the visual editor? Tournament/story modes may want carefully designed signature holes.

10. **Course naming and sharing:** Seeded courses can be shared by sharing the seed list. Should the game expose seed values to players, allowing community-created courses?

11. **Ball shadow implementation:** Use a sprite (costs 1 slot during flight) or darken bitmap pixels beneath the ball's projected ground position? Deferred for v1.

12. **Tree reflection in water:** Inverted darker stamps rendered before water dither overlay. Deferred to v1 enhancement or v2 — worth the render pipeline complexity?

13. **Stamp library biome coverage:** How many tree type × biome variants are needed for v1? Full matrix (6 types × 6 biomes × 5 bands = 180 stamps) vs. reduced set?

14. **retropixels quality validation:** Need to test retropixels AFLI output quality with golf-specific imagery (sky gradients, greens). Is the default dithering algorithm suitable or does it need tuning?

### Resolved Questions (from original list)

- ~~Ball flight arc — sprites or bitmap overlay?~~ **Resolved:** Ball is a sprite arcing over a static bitmap scene. No camera tracking during flight.
- ~~Tree sprite count per hole~~ **Resolved:** Trees are bitmap stamps, not sprites. No multiplexer limit — tree count limited only by render time at 48MHz.
- ~~Tee shot display mode~~ **Resolved:** AFLI pre-rendered at build time for v1. NUFLIX deferred to v2.

---

## Related Reference Documents

- `c64_ultimate_reference.md` — C64U hardware specs, REU registers, turbo mode
- `c64_demo_techniques_reference.md` — FLI, AFLI, NUFLI implementation details
- `c64_hybrid_sections_reference.md` — Game mode vs. cutscene mode architecture
- `c64_asset_sources_reference.md` — Graphics tools and sprite libraries
- Oscar64 repo: `github.com/drmortalwombat/oscar64` — compiler + 3D sample code
- Oscar64 tutorials: `github.com/drmortalwombat/OscarTutorials` — bitmap and graphics examples
