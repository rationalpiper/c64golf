# CLAUDE.md — C64 Golf Game Project

This file gives Claude CLI the context needed to work on this project without re-explanation. Read this first before reading any other file.

---

## What This Project Is

A golf game for the **Commodore 64 Ultimate (C64U)** — a modern FPGA-enhanced C64 with 16MB RAM expansion (REU), 48MHz CPU acceleration, multiple SID chips, and HDMI output. The game is inspired by the 1986 classic Leaderboard Golf but surpasses it in every technical dimension by exploiting hardware capabilities that were unavailable to the original developers.

The vision: tight, responsive golf gameplay with demo-quality visuals — lush procedurally generated courses, smooth sky panoramas, bitmap stamp trees composited at full AFLI resolution, and rotoscoped golfer animation — all running on authentic C64 hardware.

**Target hardware:** C64 Ultimate (Ultimate 64 or 1541 Ultimate II+)  
**Does NOT target:** Stock C64, emulators only, or other platforms  
**Status:** Design phase — architecture defined, no gameplay code written yet

---

## Repository Structure

```
c64-golf/
├── CLAUDE.md                              ← You are here
├── README.md                              ← Human-facing overview
│
├── docs/
│   ├── c64_golf_rendering_architecture.md ← PRIMARY DESIGN DOC — read this
│   ├── c64_ultimate_reference.md          ← C64U hardware specs, REU, turbo
│   ├── c64_ultimate_complete_reference.md ← Comprehensive combined reference
│   ├── c64_demo_techniques_reference.md   ← FLI, AFLI, NUFLI, raster effects
│   ├── c64_hybrid_sections_reference.md   ← Game mode vs cutscene architecture
│   ├── c64_audio_visual_complexity_matrix.md
│   ├── c64_ultimate_audio_reference.md    ← SID, GoatTracker, audio workflow
│   └── c64_asset_sources_reference.md     ← Where to find sprites, music, code
│
├── src/
│   ├── c64/                               ← C64 target code
│   │   ├── game/                          ← Oscar64 C source
│   │   │   ├── main.c
│   │   │   ├── renderer.c                 ← 3D polygon rendering pipeline
│   │   │   ├── physics.c                  ← Ball physics, wind, shot calc
│   │   │   ├── game_state.c               ← Hole/shot/phase state machine
│   │   │   └── afli.c                     ← AFLI bitmap output wrapper
│   │   └── asm/                           ← Assembly (timing-critical only)
│   │       ├── irq.asm                    ← Raster IRQ, stable raster
│   │       ├── music_player.asm           ← GoatTracker player routine
│   │       └── reu.asm                    ← REU DMA transfer routines
│   │
│   └── tools/                             ← PC-side toolchain (Python or C)
│       ├── generator/                     ← Procedural course generator
│       ├── editor/                        ← Visual course editor
│       ├── reu_packer/                    ← Builds full 16MB REU image
│       └── afli_preview/                  ← PC renderer for AFLI preview
│
├── assets/
│   ├── courses/                           ← Course seed JSON files
│   ├── sky_panoramas/                     ← AFLI panoramas by biome
│   ├── sprites/                           ← SpritePad source files
│   └── music/                             ← GoatTracker source files
│
├── build/
│   ├── Makefile
│   ├── build_reu.sh                       ← Generator → REU image pipeline
│   └── deploy.sh                          ← Copy PRG to USB for C64U testing
│
├── docker/
│   ├── Dockerfile                         ← ACME/64tass/Oscar64/VICE
│   └── docker-compose.yml
│
└── test/
    ├── validate.sh
    ├── renderer_test.c                    ← PC-side 3D math unit tests
    └── generator_test.py                  ← Course generator validation
```

---

## The Core Technical Architecture

### The Problem With Leaderboard (1986)

Leaderboard had to fit 4 courses, 72 holes, all polygon data, golfer animation, and a 10KB bitmap display buffer into **64KB simultaneously**. It solved this with ~30 reusable polygon shapes and real-time 3D perspective rendering at 1MHz — which took 3–4 visible seconds per scene. The sparse look was a constraint, not a choice.

### Our Solution: Layered Hybrid Rendering

The screen is split into two independent layers solved with different techniques:

```
┌─────────────────────────────────────────────────────────┐
│  TOP ~80 ROWS: SKY — Pre-rendered AFLI panorama from REU │
│  Changes with facing direction only (not ball position)  │
├─────────────────────────────────────────────────────────┤
│  BOTTOM ~120 ROWS: GROUND — Real-time 3D polygons at 48MHz│
│  Changes with ball position and facing direction         │
├─────────────────────────────────────────────────────────┤
│  SPRITE LAYER — Golfer, ball, flag, cursor (gameplay only)│
└─────────────────────────────────────────────────────────┘
```

**Sky layer:** A wide AFLI panorama stored in the REU. When the player rotates aim direction, a column-offset slice is DMA-fetched from the REU. The sky never depends on ball position — only compass bearing. Skyline tree lines are baked into the panorama art.

**Ground layer:** Real-time polygon rendering using Oscar64 C with `<gfx/vector3d.h>`. Runs **once per shot** (not per frame), so speed is not critical. At 48MHz the entire scene renders in a fraction of a second — no visible redraw. Uses the painter's algorithm (back-to-front polygon sort and fill). AFLI output via a thin wrapper that intercepts bitmap writes and updates the 8 interleaved screen RAM banks.

**Display mode:** AFLI (Advanced FLI) — 320×200 full resolution, 2 colors per 8×1 pixel strip. Far richer color gradients than Leaderboard's multicolor bitmap (4 colors per 8×8 block).

---

## Language Strategy

### Assembly (ACME or 64tass) — timing-critical only:
- Raster IRQ handlers (AFLI display, stable raster)
- Music player (GoatTracker exported routine)
- REU DMA routines (sky fetch, stamp fetch, background restore)

### C (Oscar64 compiler) — everything else:
- All 3D rendering math (`<gfx/vector3d.h>`, `<gfx/bitmap.h>`)
- Game state machine
- Ball physics and shot calculations
- Course data loading and management
- UI and scoring logic

**Key insight:** C at 48MHz turbo ≈ assembly at 16MHz. The 3D renderer runs once per shot, so even if it were slow it wouldn't matter. Writing perspective math in assembly would be hundreds of lines of fragile code; in C it's readable and debuggable on PC before ever touching the C64.

Oscar64 ships with exactly the 3D math needed:
- `<gfx/vector3d.h>` — vectors, matrix transforms, perspective projection
- `<gfx/bitmap.h>` — hires bitmap drawing
- Working samples: flat-shaded 3D with painter's algorithm, 12.4 fixed-point wireframe cube

---

## Trees and Vegetation

*Revised: Trees are bitmap stamps, NOT billboard sprites. The sprite approach was removed entirely for v1.*

Trees are **bitmap stamps** — pre-drawn pixel art images composited directly into the AFLI bitmap during the per-shot render pass at 48MHz. Each tree's world position is projected through the same perspective transform as ground polygons. The projected distance selects a stamp from a library of 4–5 size bands (far ~8×12px through foreground ~48×64px), and the stamp is masked-blit onto the bitmap (only "on" pixels are written). Trees are composited back-to-front after ground polygons, extending the painter's algorithm.

This approach eliminates the need for sprite multiplexer assembly code, raster IRQ scheduling for trees, and avoids AFLI FLI raster timing conflicts entirely. All 8 hardware sprites are free for gameplay elements. Tree count per scene is limited only by render time at 48MHz, not by a multiplexer ceiling.

Flowers and small vegetation use the same technique with smaller stamps (8×8 or similar). Distant forest lines on the horizon remain baked into the sky panorama — beautiful AFLI quality at zero runtime cost.

---

## Sprite Budget State Machine

*Revised: No sprites used for trees (trees are bitmap stamps). All 8 hardware sprites are dedicated to gameplay elements.*

**Nothing is a sprite unless it is moving.** Stationary elements are baked into the bitmap; when they need to move again, the clean background is DMA-restored from REU.

| Phase | Golfer | Ball | Flag | Cursor | Other | Free |
|---|---|---|---|---|---|---|
| Aiming | 0 (baked) | 0 (baked) | 1 | 1 | 1 | 5 |
| Swing (pre-contact) | 6 | 0 (baked) | 0 (baked) | 0 | 0 | 2 |
| Swing (post-contact) | 6 | 1 | 0 (baked) | 0 | 0 | 1 |
| Ball flight | 0 (baked) | 1 | 0–1 | 0 | 0 | 6–7 |
| View transition | 0 | 0 | 0 | 0 | 0 | 8 |

The golfer uses 6 sprites during the swing — 2 per color layer (upper body + lower body stacked vertically for shirt/hat, trousers, arms/club), matching Leaderboard's proven 6-sprite approach. The golfer figure is ~24×42 pixels tall. The swing has two sub-phases: pre-contact (6 golfer, 0 ball, 2 free) and post-contact (6 golfer, 1 ball, 1 free). Ball/flag are baked into bitmap when stationary; sprite only when moving. Ball flight uses a static scene — the ball sprite arcs across a frozen bitmap, and the scene redraws after landing. Ball shadow: deferred — could be sprite (1 slot) or darkened bitmap pixels.

---

## Procedural Course Generation

**No real courses.** Real courses require licensing, survey data, and constrain visual design. Generated courses are designed to be fun, not accurate. A seeded PRNG ensures the same seed always produces the same hole.

A hole is ~20–30 parameters: par, length, dogleg angle/position, fairway width, green shape/size, hazard list, tree density, elevation, biome. The generator (PC-side Python or C) derives all polygon geometry from these parameters and outputs binary hole data for the REU.

**Biomes** control both the sky panorama (DMA-fetched from REU) and terrain color palette: Parkland, Links, Desert, Coastal, Mountain, Autumn.

**Build pipeline:** `course_data.json` → `generator.py` → `hole_XX.bin` → `reu_packer.py` → `game_reu.bin` → USB → C64U

A visual editor (PC-side) allows overhead editing of generated holes, outputting the same JSON format.

---

## REU Memory Layout (16MB)

```
Banks 0–3     (256KB)   Game engine, physics, UI code
Banks 4–7     (256KB)   Current hole polygon data + game state
Banks 8–15    (512KB)   Sky panoramas (all biomes + variants)
Banks 16–19   (256KB)   Tree/vegetation bitmap stamp library
Banks 20–24   (320KB)   Pre-rendered AFLI tee shots (18 holes × ~17KB)
Banks 25–47   (1.4MB)   Hole polygon data library (all courses)
Banks 48–79   (2MB)     Pre-rendered screens (intro, scorecard, etc.)
Banks 80–127  (3MB)     Golfer animation frames, sprite sets
Banks 128–191 (4MB)     Music, SID data, sound effects
Banks 192–255 (4MB)     Additional courses, expansion content
```

Tee shot views are pre-rendered at **AFLI quality** (~17KB per hole) at build time via retropixels, giving maximum first impression per hole. NUFLIX tee shots (near-photographic, ~32KB) are a v2 upgrade option.

---

## C64U Hardware Quick Reference

| Feature | Spec |
|---|---|
| CPU turbo | Up to 48MHz via `$D031` register |
| REU size | 16MB, DMA at ~1MB/sec |
| REU registers | `$DF00–$DF0A` |
| SID chips | 2 physical + up to 8 emulated UltiSID |
| Display | HDMI + analog, PAL 50Hz |
| Bad lines | Software-controllable on Ultimate 64 |

Enable turbo: `*(char*)0xD031 = 15;` (48MHz)  
Disable turbo: `*(char*)0xD031 = 0;` (1MHz — required before display/I/O)

REU FETCH (REU → C64): command `$91` at `$DF01`  
REU STASH (C64 → REU): command `$90` at `$DF01`

---

## Development Environment

- **Assembler:** ACME or 64tass (both available in Docker)
- **C compiler:** Oscar64 (`github.com/drmortalwombat/oscar64`)
- **Emulator:** VICE with REU enabled (16384KB) for testing
- **Hardware testing:** USB storage + DMA Load on C64 Ultimate
- **Docker:** Pre-configured environment in `docker/`
- **Validation:** `test/validate.sh`

Oscar64 compile: `oscar64 -O2 -o game.prg main.c renderer.c physics.c game_state.c`  
With REU target: `oscar64 -O2 -tm=reu -o game.prg main.c`

---

## Key Design Decisions Already Made

These are settled — don't revisit without good reason:

1. **AFLI display mode for gameplay** — 320×200 hires, 2 colors per 8×1 strip. CPU and sprites free for game logic.
2. **NUFLIX for static screens only** — title, scorecard, beauty views. Consumes 100% CPU + all sprites. Not usable during gameplay.
3. **Sky = REU panorama + column offset** (not rendered, not pre-stored per-position)
4. **Ground = real-time C polygons at 48MHz turbo** with terrain-specific fill patterns (not pre-rendered, not tile-based)
5. **Painter's algorithm** for polygon depth sorting (back-to-front fill)
6. **Trees = bitmap stamps** composited into AFLI bitmap during per-shot render (NOT billboard sprites — revised from original design)
7. **Sprite budget: all 8 sprites for gameplay only** — no sprites for trees. Golfer uses 6 sprites during swing (matching Leaderboard). Bake/restore pattern using REU for background storage.
8. **No real courses** — procedural generation with seeded PRNG
9. **Biome system** for visual variety (sky panorama + color palette per biome)
10. **Tee shot = AFLI pre-rendered at build time** via retropixels (~17KB per hole). NUFLIX tee shots deferred to v2.
11. **Oscar64 C for all 3D math** — debuggable on PC, portable to C64
12. **Static camera during ball flight** — ball sprite arcs over frozen bitmap, scene redraws after landing
13. **Fill patterns for terrain** — Oscar64's NineShadesOfGrey + custom patterns for fairway/rough/bunker/water differentiation
14. **retropixels for AFLI asset pipeline** — fully scriptable PNG→AFLI conversion (Node.js CLI)

---

## Open Design Questions

Questions not yet resolved — flag these for discussion:

1. Does the ground redraw on every aim rotation, or only on shot completion? (Sky scrolls during aiming — decided. Ground frequency still open.)
2. Does the green use the same polygon system or a dedicated height-map for slope?
3. Weather variation — static per round or dynamic between holes?
4. FLI bug (leftmost 24px) — UI panel or raster-split to black?
5. Golfer idle animation during aiming — costs 6 sprite slots if enabled
6. Flag animation frame count and wind-speed-driven rate
7. Course generator language — Python (fast iteration) vs C (shared math)?
8. How many biomes ship with v1?
9. Procedural vs curated holes — all seeded, or mixed with hand-crafted?
10. Expose seed values to players for community course sharing?
11. Ball shadow — sprite (1 slot) or darkened bitmap pixels? Deferred for v1.
12. Tree reflections in water — inverted darker stamps before water dither? Deferred to v1 enhancement or v2.
13. Stamp library biome coverage — full matrix (6 types × 6 biomes × 5 bands) vs. reduced set for v1?
14. retropixels quality validation — test with golf-specific imagery (sky gradients, greens)

Resolved (previously open):
- ~~Ball flight arc — sprites or bitmap overlay?~~ → Ball is a sprite over static bitmap.
- ~~Tree count per hole (multiplexer limit)?~~ → Trees are bitmap stamps; no multiplexer limit.
- ~~Tee shot display mode?~~ → AFLI pre-rendered for v1. NUFLIX deferred to v2.

---

## Primary Reference Document

For full technical detail on any of the above, read:

**`docs/c64_golf_rendering_architecture.md`**

This is the master design document. All other docs (`c64_ultimate_reference.md`, `c64_demo_techniques_reference.md`, etc.) are reference material for specific hardware/technique questions.
