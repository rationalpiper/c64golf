# C64 Golf Game — Rendering Architecture Reference

*A technical design document capturing the hybrid rendering approach for the C64U golf game project.*

**Created:** April 2026  
**Status:** Design Phase

---

## Overview

This document describes the layered rendering architecture for a Leaderboard-inspired golf game targeting the C64 Ultimate (C64U). The approach was derived by studying how the original Leaderboard worked technically and identifying how the C64U's unique capabilities (16MB REU, 48MHz turbo CPU) allow a fundamentally better solution.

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
│   Golfer, ball, flag, trees on skyline                   │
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
- Water hazards
- Sand bunkers
- Green with contour detail
- Tree lines (rendered as sprites along the horizon)
- Directional markers and yardage indicators

All polygons are stored in the REU. The active hole's polygon data is fetched into 64KB at hole load time.

### Render Pipeline Per Shot

```
1. Ball lands at new position
2. Calculate 3D perspective matrix from (x, y, facing_angle)
3. Project all ground polygons through perspective transform
4. Render polygon outlines and fills into bottom portion of bitmap
5. DMA fetch sky panorama slice into top portion of bitmap
6. Position golfer sprites
7. Display complete frame
```

At 48MHz, steps 2–4 complete in a fraction of a second — no visible redraw.

### Display Mode: AFLI

Both layers are rendered into a single **AFLI (Advanced FLI)** bitmap:

- **Resolution:** 320×200 (full hires, no pixel doubling)
- **Color capability:** 2 colors per 8×1 pixel strip (vs. Leaderboard's 4 colors per 8×8 block)
- **Memory required:** ~16KB (8KB bitmap + 8×1000 bytes screen RAM)
- **Effect:** Per-raster-line color changes enable sky gradients, terrain shading, and smooth horizon transitions

The FLI bug (leftmost ~24 pixels show garbage) is hidden behind the UI panel on the left side of the screen.

---

## Trees, Vegetation, and Billboard Sprites

### The Problem

Trees, bushes, and plants cannot be represented as ground polygons — they are vertical objects with complex silhouettes. A dedicated 3D geometry approach for foliage would be prohibitively expensive. The solution used by virtually every 3D game on limited hardware — from Wolfenstein 3D to early flight simulators — is **billboard sprites**.

### Billboard Sprite Technique

Every tree or plant exists as a **3D world coordinate** in the hole data, just like any polygon vertex. The rendering pipeline:

1. Project the tree's world (x, y) position through the same perspective transform used for ground polygons
2. The resulting screen X and screen Y give exact placement on screen
3. Screen Y directly encodes distance — higher on screen = farther away
4. Place a multiplexed sprite at that screen position

This maps perfectly onto the C64 sprite multiplexer. The multiplexer already needs sprites sorted by screen Y (top to bottom) for its IRQ scheduling — and screen Y is exactly the same as distance order, which is also the correct back-to-front draw order for occlusion. The two requirements solve each other.

### Distance Scaling

The C64's sprite X-expansion register ($D01D) provides two effective sizes. This is supplemented by using different sprite designs for distance bands:

| Distance Band | Sprite Design | X-Expand |
|---|---|---|
| Near (foreground) | Detailed full tree | Yes |
| Mid | Simplified silhouette | No |
| Far | Small shape / single char | No |

The sprite pointer is updated as distance changes between shots, giving a coarse but effective sense of depth.

### Skyline Trees

Distant forest lines on the horizon change very slowly as the ball moves around the course. These are **baked directly into the sky panorama art** stored in the REU. No sprites required, no computation — and they can be rendered at full AFLI quality with rich color gradients. This is the most visually impactful use of the technique.

### Occlusion

Sprite-to-background priority register ($D01B) controls whether each sprite appears in front of or behind the bitmap. Trees in the foreground get priority over the ground polygons. Trees at the horizon are baked into the sky panorama and need no occlusion handling.

### Flowers and Low Vegetation

Small decorative plants near the foreground do not need to scale dramatically with distance. These can be:
- Small sprites near the camera position
- Character-mode decorations in the foreground strip of the ground layer
- Baked into the ground polygon fills as color variation

They are decorative rather than gameplay-relevant obstacles, so approximate positioning is acceptable.

---

## Sprite Budget State Machine

### Core Insight

**Nothing needs to be a sprite unless it is moving.** The C64 sprite system exists to overlay animated objects on a static bitmap background. The moment an object is stationary, it is cheaper and often better-looking to bake it directly into the bitmap, freeing the sprite slot for something that actually needs it.

The game has four distinct phases with completely different sprite needs. The system transitions between these phases, reallocating the sprite budget to match exactly what is happening on screen.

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
| Wind indicator | Sprite or UI | 1 |
| Ball (on ground) | Baked into bitmap | 0 |
| Trees / vegetation | Multiplexed sprites | 20–40 |

**Visual focus:** Course overview, aim direction, wind reading. Trees look their richest here.

---

### Phase 2: Swing Animation

The golfer is animating through the swing sequence. The flag can freeze — the player's eyes are on the golfer and power meter. Trees continue quietly in the background.

| Element | Approach | Sprites |
|---|---|---|
| Golfer (animating, 3 parts) | 3 sprites | 3 |
| Flag (frozen mid-wave) | Baked into bitmap temporarily | 0 |
| Aim cursor | Removed | 0 |
| Ball (at address position) | Baked into bitmap | 0 |
| Trees / vegetation | Multiplexed sprites | 20–30 |

**Visual focus:** Golfer animation is the entire focus. Rotoscoped swing is the star of this phase. All available budget goes to making the golfer look good.

---

### Phase 3: Ball in Flight

The golfer is frozen post-swing or baked into bitmap. The ball is the only moving element. This is the most visually active moment — the ball arcing across the course with trees scrolling past.

| Element | Approach | Sprites |
|---|---|---|
| Ball | Sprite | 1 |
| Ball shadow (on ground) | Sprite | 1 |
| Ball arc / trajectory indicator | Sprite | 1 |
| Golfer (frozen, post-swing) | Baked into bitmap | 0 |
| Flag | Baked or single sprite | 0–1 |
| Trees / vegetation | Multiplexed sprites | 30–50 |

**Visual focus:** Ball flight. Maximum tree budget available — the course looks its most lush exactly when the player is watching the ball arc over it.

---

### Phase 4: View Transition (Between Shots)

Screen is fading or transitioning. The REU DMA fetch and polygon render are running. All sprites are freed. No visual elements need to be active during this phase.

| Element | Approach | Sprites |
|---|---|---|
| Everything | Sprites disabled | 0 |
| Background work | REU DMA + polygon render | — |

---

### Sprite Budget Summary

| Phase | Golfer | Ball | Flag | Cursor | Available for Trees |
|---|---|---|---|---|---|
| Aiming | 0 (baked) | 0 (baked) | 1 | 2 | ~40–50 |
| Swing | 3 | 0 (baked) | 0 (baked) | 0 | ~30–40 |
| Ball flight | 0 (baked) | 2–3 | 0–1 | 0 | ~40–50 |
| Transition | 0 | 0 | 0 | 0 | 0 (disabled) |

The visual richness and gameplay intensity always align — the course has the most trees visible precisely when the player is most engaged watching the shot in flight.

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

    // 1. Build view transform from camera position and angle
    Vector3D cam_pos = {cam_x, 0, cam_y};
    Matrix3D view_matrix;
    matrix_rotate_y(&view_matrix, facing_angle);
    matrix_translate(&view_matrix, &cam_pos);

    // 2. Project and collect all visible ground polygons
    for (int i = 0; i < hole_polygon_count; i++) {
        project_polygon(&polygons[i], &view_matrix, &projected[i]);
    }

    // 3. Painter's algorithm: sort back-to-front by depth
    sort_polygons_by_depth(projected, hole_polygon_count);

    // 4. Scan-line fill each polygon into the bitmap
    for (int i = 0; i < hole_polygon_count; i++) {
        if (projected[i].visible) {
            fill_polygon(&projected[i]);  // inner loop → asm helper
        }
    }

    // 5. Project billboard tree positions → sprite Y coordinates
    for (int i = 0; i < tree_count; i++) {
        project_billboard(&trees[i], &view_matrix, &sprite_list[i]);
    }

    // 6. Sort sprite list by screen Y for multiplexer
    sort_sprites_by_y(sprite_list, tree_count);
}
```

This is maintainable, debuggable C. The equivalent in assembly would be hundreds of lines of fragile code where a single sign error in the perspective divide takes days to find.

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

Everything above this wrapper — all the 3D math, polygon projection, painter's algorithm — is completely unaware of the display format. The wrapper is small and isolated.

### Development Workflow Advantage

Oscar64 compiles and runs on desktop (Windows, Mac, Linux). The entire 3D rendering pipeline can be written and debugged on PC using standard C, with `printf` for intermediate values and visual output to a window. Only when the math is proven correct does it move to C64 target — at which point you swap the output layer from SDL/framebuffer to the AFLI wrapper. No assembly required anywhere in the 3D stack.

---

## REU Storage Layout for Golf

```
REU BANK ALLOCATION (suggestion)
─────────────────────────────────────────────
Banks 0–3     (256KB)   Game engine, physics, UI code
Banks 4–7     (256KB)   Current hole polygon data + game state
Banks 8–15    (512KB)   Sky panoramas (all variants, all courses)
Banks 16–47   (2MB)     Ground textures / polygon libraries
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

The exception: the **tee shot view** for each hole could be fully pre-rendered at NUFLI quality (32KB, near-photographic color) since it is always from a fixed position. This gives the first impression of each hole maximum visual impact.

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
| Tee shot view | Computed same as all others | Full NUFLI pre-rendered, max quality |
| Memory constraint | Everything in 64KB simultaneously | Ground in 64KB; sky/assets in 16MB REU |
| Development workflow | On-hardware only | Debug on PC, deploy to C64 |

---

## Render Frame Budget (PAL, 50Hz)

One frame = 312 raster lines × 63 cycles = ~19,656 cycles at 1MHz.  
At 48MHz turbo: equivalent of ~943,488 cycles per frame for non-display computation.

| Task | Estimated Cycles (48MHz) | Notes |
|---|---|---|
| Perspective matrix calculation | ~5,000 | Per shot, not per frame |
| 50-polygon projection + render | ~200,000 | Per shot, not per frame |
| Sky column DMA fetch | ~15,000 | Per aim update |
| Sprite positioning | ~2,000 | Per frame during aiming |
| Physics / ball flight calc | ~50,000 | Per shot |

Ground rendering happens **once per shot**, not per frame. During aiming, only the sky panorama offset changes (very cheap). This means the gameplay loop is lightweight at 50Hz.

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
| Sky panoramas | Multipaint (AFLI/FLI export), NUFLI editor |
| Course generator | Python or C — PC-side build tool, outputs polygon binary |
| Visual course editor | Custom PC tool — overhead 2D view, parameter sliders |
| Tee shot NUFLI screens | NUFLI editor — one per hole, pre-rendered from tee position |
| Golfer sprites | SpritePad, rotoscoped from video reference |
| Music | GoatTracker (multi-SID) |

## Code Libraries Used

| Library | Source | Purpose |
|---|---|---|
| `<gfx/vector3d.h>` | Oscar64 built-in | 3D vectors, matrix transforms, perspective projection |
| `<gfx/bitmap.h>` | Oscar64 built-in | Hires bitmap drawing, line rasterization |
| Painter's algo sample | Oscar64 samples | Flat-shaded polygon rendering reference |
| Wireframe cube sample | Oscar64 samples | 12.4 fixed-point 3D math reference |
| AFLI output wrapper | Custom (thin) | Intercepts bitmap writes, updates FLI screen RAM banks |
| Sprite multiplexer | Assembly (existing) | Tree billboard display, sorted by screen Y |
| REU DMA routines | Assembly (existing) | Sky panorama fetch, hole data swap |

---

## Open Design Questions

1. **Aiming UI during rotation:** Does the ground redraw on every aim direction change, or only on shot completion? Real-time ground redraw during aiming would be impressive but needs CPU budget analysis.

2. **Green rendering:** Putting requires slope visualization. Does the green use the same polygon system, or a dedicated height-map renderer?

3. **Ball flight arc:** Rendered as sprites during flight, or a separate bitmap overlay?

4. **Weather variation:** Single sky panorama per round, or dynamic switching (clouds moving) between holes?

5. **FLI bug mitigation:** UI panel on left edge (Leaderboard style), or raster-split that section to solid color?

6. **Tree sprite count per hole:** How many trees are defined in world space per hole? Need to establish a budget that balances visual richness against the multiplexer's practical limit of ~50 sprites per screen.

7. **Golfer idle animation:** When the golfer is baked into the bitmap during aiming, does he animate at all (breathing, fidgeting)? Even a subtle idle animation would require the sprite to remain active and costs 3 sprite slots.

8. **Flag animation fidelity:** The flag blowing in the wind during aiming is a nice visual touch. How many frames of animation, and does wind speed/direction affect the animation rate?

9. **Course generation language:** Python for rapid iteration vs. C to share math with the C64 renderer. Shared fixed-point math library would guarantee polygon data consistency between generator and renderer.

10. **Biome count:** How many distinct biomes ship with the game? Each requires a unique sky panorama and terrain color palette. More biomes = more REU storage for panoramas vs. more courses.

11. **Procedural vs. curated balance:** Are all 18 holes on a course generated from seeds, or are some hand-crafted in the visual editor? Tournament/story modes may want carefully designed signature holes.

12. **Course naming and sharing:** Seeded courses can be shared by sharing the seed list. Should the game expose seed values to players, allowing community-created courses?

---

## Related Reference Documents

- `c64_ultimate_reference.md` — C64U hardware specs, REU registers, turbo mode
- `c64_demo_techniques_reference.md` — FLI, AFLI, NUFLI implementation details
- `c64_hybrid_sections_reference.md` — Game mode vs. cutscene mode architecture
- `c64_asset_sources_reference.md` — Graphics tools and sprite libraries
- Oscar64 repo: `github.com/drmortalwombat/oscar64` — compiler + 3D sample code
- Oscar64 tutorials: `github.com/drmortalwombat/OscarTutorials` — bitmap and graphics examples
