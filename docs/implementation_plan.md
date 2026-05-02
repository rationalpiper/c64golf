# C64 Golf — Implementation Plan

*Phased development and testing plan for the C64U golf game.*

**Created:** April 2026
**Status:** Phase 1 standard-hires 3D pipeline validated on hardware; pivoting gameplay exploration away from AFLI toward standard-hires/multicolor split-screen rendering

---

## Overview

This document outlines the phased approach to building and validating the C64 Golf game. Each phase proves specific technical capabilities before building on them. All C64U-specific testing is performed on real hardware via USB deployment.

**Video standard policy:** NTSC is the primary user-facing target for v1 because the initial expected audience is U.S.-based. Do not require users to switch the C64U to PAL unless a later feature has a proven PAL-only requirement and the design explicitly accepts that tradeoff. The current standard-hires ground renderer should be compatible with both NTSC and PAL because it is not raster-timed: it draws into a bitmap, then displays it. Future probes should report raw CIA ticks plus elapsed milliseconds/seconds, with PAL and NTSC frame estimates shown separately when frame counts are useful. Gameplay animation, ball flight, swing timing, cursor blink, and music tempo should use elapsed time or per-standard constants instead of assuming one video frame rate. Any raster-timed feature, including AFLI, split-screen sky/horizon bands, stable raster IRQs, or badline-sensitive tricks, requires separate PAL and NTSC validation before becoming a gameplay dependency.

For visual hardware probes, use VICE screenshots and hardware observations as the comparison baseline; expected-screen SVG mockups have been retired because they did not match observed AFLI behavior.

Use the host-side VICE screenshot analyzer before continuing the AFLI raster ladder. The analyzer scans PNG pixels from top-left to bottom-right and produces concrete summaries of palette, per-row color runs, solid-region bounds, horizontal/vertical bars, shifted bands, and screenshot diffs.

---

## Phase 1: Foundation Proofs (CURRENT)

**Status:** Standard-hires 3D pipeline hardware validated; AFLI tiny REU bitmap bake/restore probe hardware-matched

**Goal:** Prove that the core building blocks work individually.

| Test | What It Proves | Status |
|------|---------------|--------|
| Oscar64 toolchain | Compiler installed, produces working .prg | PASS on hardware via `hello_test.prg` |
| Hires bitmap drawing | VIC bank setup + Oscar64 bitmap polygon fill | PASS on hardware via `bitmap_probe.prg` |
| 3D projection | vector3d.h perspective projection draws stable screen coordinates | PASS on hardware via `projection_probe.prg`; minor left/right asymmetry observed in horizontal bars |
| 3D projected polygon fill | projected points feed Oscar64 bitmap polygon fill | PASS on hardware via `filled_projection_probe.prg` |
| 3D terrain-shaped fill | view-space terrain trapezoids through projection + bitmap fill | PARTIAL PASS on hardware via `terrain_probe.prg`; user said output was close to the intended terrain layout |
| 3D terrain calibration | labelled view-space terrain landmarks | PASS on hardware via `terrain_landmark_probe.prg` after switching to vector-drawn labels |
| 3D painter sorting | overlapping terrain-like shapes sorted back-to-front | PASS on hardware via green/black `painter_sort_probe.prg` |
| 3D terrain rendering | calibrated terrain projection plus camera/view matrix setup | PASS on hardware via `camera_view_probe.prg` |
| AFLI display setup | 8 screen-bank synthetic per-scanline color proof | PROGRESSING: original `afli_probe.prg` and `afli_probe_asm.prg` flashed; direct rasterirq `$D011` slots are stable; badline-aligned sparse `$D018` switching is stable; split `$D018`/`$D011` slots are stable through 64 lines but fail at 65+ lines; compact `$D018`-only and constant-`$D011` kernels passed; fixed/loop-counter D011 phase probes only reduced artifacts; `afli_d011_d012sync_probe.prg` matched VICE and hardware; combined `afli_d011_d012sync_d018_probe.prg` also matched VICE and hardware; `afli_8bank_stripe_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_left_edge_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_overlay_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_gameplay_sprite_layout_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_phase_transition_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_animation_timing_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_reu_bake_restore_probe.prg` passed tiny REU bitmap bake/restore over the compact AFLI + gameplay sprite baseline and matched real C64U hardware; `afli_reu_color_byte_restore_probe.prg` passed one-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_color_row_restore_probe.prg` passed four-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_color_8cell_row_restore_probe.prg` passed eight-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_color_4x2_restore_probe.prg` passed 4x2 staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_4x2_bitmap_color_restore_probe.prg` passed combined 4x2 bitmap plus staged screen-page/color-byte restore in VICE and looked correct to the user; `afli_reu_4x2_bitmap_color_simple_probe.prg` passed the simplified visual combined restore diagnostic in VICE with a 15-color palette, no likely shifted bands, no calibrated wide black rectangle, and a `0.0%` repeat-capture diff; `afli_reu_4x2_bitmap_color_cleanup_probe.prg` passed stability checks but did not remove the remaining light-grey vertical regions |
| 48MHz turbo mode | Turbo activates on C64U, measurable speedup, stable return to 1MHz | PASS on hardware via `turbo_probe.prg`; observed about 13x-14x after C64U menu set to `U64 Turbo Registers` |
| REU DMA | Stash/fetch round-trip works, multi-bank addressing, presence detection | PASS on hardware via `reu_test.prg` |

**Output:** foundation .prg files in `build/` for C64U hardware testing, plus targeted probes that isolate bitmap drawing and turbo behavior.

**Current feasibility note:** the local workspace now has Oscar64 v1.32.271 installed under `.tools/oscar64/oscar64/bin/oscar64.exe`, and the Phase 1 proof PRGs compile successfully.

**Hardware results reference:** detailed observations and lessons are captured in `docs/c64u_hardware_feasibility_reference.md`.

**Immediate follow-up:** Gameplay rendering is pivoting away from AFLI for now. The compact AFLI work remains useful evidence, but `afli_reu_4x2_bitmap_color_cleanup_probe.prg` showed that even stable AFLI probes still carry distracting grey-column artifacts. The near-term path is to prove a simpler, more controllable visual stack: standard-hires ground rendering first, then a possible vertical split with multicolor sky/horizon and standard-hires gameplay terrain. The standard-hires 3D pipeline already works on hardware: fixed 2D bitmap polygons, 3D projection, projected fills, terrain-shaped fills, vector labels, painter sorting, and camera/view setup have all passed.

**Current timing result:** `src/c64/game/polygon_budget_turbo_probe.c` measured standard-hires Oscar64 polygon-fill redraw time for 10, 25, 50, and 100 terrain-like quads at normal speed and with `$D031=15`. On real C64U hardware with `Turbo Control: U64 Turbo Registers`, the displayed frame estimates were `13/25/45/85` at 1MHz and `0/0/1/1` with turbo. This validates 50-100 standard-hires polygons as practical near-term probe territory.

**Recorded hardware table:**

```text
POLYS   1MHZ FR   TURBO FR
10      13        0
25      25        0
50      45        1
100     85        1
```

**Current probe result:** `src/c64/game/standard_hires_course_model_probe.c` renders a richer standard-hires-only course-model visual using the measured budget: curved fairway ribbon, green, bunkers, water, rough boundaries, and terrain fill patterns. It passed on real C64U hardware.

**Current probe built:** `src/c64/game/multi_hole_standard_hires_probe.c` renders four standard-hires-only course-model variants in one PRG, cycling to the next variant on any keypress. It deliberately avoids AFLI, REU, sprites, split-screen, and tree stamps. The variants cover dogleg left, dogleg right with water carry, bunker-heavy approach, and a shifted green/approach target while staying within the measured 50-100 polygon headroom.

**Multi-hole hardware result:** PASS. All four key-cycled standard-hires hole variants worked on real C64U hardware. The upper-left signature-like line with a small vertical rectangle is the intentional variant-ID bitmap marker, not a glitch.

**Current timing/detail probe result:** PASS. `src/c64/game/standard_hires_detail_timing_probe.c` measures 50/75/100 polygon standard-hires scenes at 1MHz and `$D031=15`, displays a frame table, then key-cycles the three visual scenes. Real C64U hardware displayed `66/98/130` frames at 1MHz and `1/2/2` frames with turbo. The original `getch()` handoff and first `getchx()` polling rebuild both did not respond to keypresses after the timing table, likely because this probe borrows CIA timers for measurement. The raw keyboard-matrix polling rebuild worked: pressing a key after the results screen entered visual mode, and subsequent keypresses cycled the scenes. It deliberately keeps the same standard-hires-only constraints: no AFLI, no REU, no sprites, no split-screen, and no tree stamps.

**Current perspective refinement probe:** `src/c64/game/standard_hires_perspective_refinement_probe.c` is a standard-hires-only course detail refinement focused on foreshortening. It uses integer course-space projection so the fairway widens near the camera, compresses toward the horizon, and distance-scaled hazards/green can be tuned before the generator adopts the model. It key-cycles three perspective tunings with raw keyboard-matrix polling. Initial hardware feedback was positive, then the camera tunings were updated to lower the horizon slightly and reserve more vertical room for sky/horizon art.

**Current golfer scale probe built:** `src/c64/game/standard_hires_golfer_scale_probe.c` overlays a simple three-hardware-sprite golfer placeholder on the lower-horizon standard-hires perspective scene. This is a scale/composition check only: no REU, AFLI, split-screen, tree stamps, animation, or sprite phase logic. `build/standard_hires_golfer_scale_probe.prg` has been copied to USB for hardware testing. Golfer implementation is paused after the static sprite-editor work while the course-model pipeline starts.

**Current course-model tool:** `src/tools/course_model_editor/` is now a standalone browser preview/generator. It loads four hardcoded yard-based hole examples, can append constrained random sample holes, generates standard-hires-friendly base/rough, fairway, green, water, and bunker polygons, previews both top-down and C64-style perspective views, reports terrain counts, supports 50/75/100 polygon targets plus high-detail 200/300 redraw-probe targets, and exports debug JSON plus Oscar64-friendly C arrays using signed 12.4 fixed-point yard coordinates. It includes simple 2.5D elevation editing for centerline stations, quick flat/uphill/valley/rolling presets, an elevation profile graph, and automatic green/hazard elevation syncing from the profile. It deliberately remains a preview/generator, not a full editor, and does not add Blender, AFLI, REU, split-screen, tree stamps, or golfer animation.

**Current generated-hole hardware probe result:** PASS. `src/c64/game/generated_hole_standard_hires_probe.c` is the first C64 PRG built from the course-model pipeline's dogleg-left draw list. To preserve the existing `$4000` screen / `$6000` bitmap layout, the source export is projected into a compact 300-record standard-hires quad list before embedding; the PRG still renders real course-model polygons rather than synthetic benchmark quads. It stays standard-hires only, uses the existing `$D031=15` turbo-wrapped bitmap polygon path, reports raw CIA ticks plus NTSC elapsed milliseconds/seconds and separate PAL/NTSC frame estimates, and uses raw keyboard-matrix polling after timing. Build output: `build/generated_hole_standard_hires_probe.prg`. Real C64U hardware ran the probe successfully; detailed timing values are still pending capture.

**Next validation step:** record both timing-table pages from `generated_hole_standard_hires_probe.prg`: normal `N` rows and turbo `T` rows for 100/200/300 polygons. Use those values to decide whether the generator budget should stay around 50-100, expand toward 200-300 for richer once-per-shot redraws, or split into fast-preview and rich-redraw modes. Preserve the current constraints: no AFLI, no REU, no split-screen, no tree stamps, and no golfer animation.

**Planned follow-up after timing capture:** do not implement more generator changes until the 100/200/300 hardware timings are recorded. If 300 polygons remains comfortably quick with `$D031=15`, tune the generator toward richer once-per-shot scenes. If 200 polygons is good but 300 feels too slow, plan separate budgets: a fast 100-polygon preview/interaction view and a richer 200-polygon final redraw. If only 100 polygons feels good, keep the generator conservative and add richness through better polygon prioritization rather than raw count. Once the budget is chosen, improve the high-detail output quality by making extra polygons semantically useful: better green and apron shaping, more deliberate hazard edges, dogleg-side rough, and yard-based camera presets per hole.

## Next Phase: 2.5D Course Model To Polygon Pipeline

**Status:** FIRST HOST PREVIEW BUILT

**Goal:** Build a PC-side course model pipeline that turns golf-hole design data into the 50-100 standard-hires terrain polygons already validated on C64U hardware.

The immediate need is a constrained golf-specific model that preserves real course measurements while producing C64-friendly polygon draw lists.

### 1. Hole Model JSON

Define a compact, hand-editable hole model in yards:

- `z`: distance down the hole from tee
- `x`: lateral left/right offset from the centerline
- `elev`: elevation at a station or feature
- `fairwayWidth`: width at centerline stations
- `green`: center, radius/shape, elevation
- `hazards`: water, bunkers, rough islands, carry zones

Initial example shape:

```json
{
  "par": 4,
  "lengthYards": 410,
  "centerline": [
    { "z": 0, "x": 0, "elev": 0, "fairwayWidth": 34 },
    { "z": 120, "x": -20, "elev": 4, "fairwayWidth": 38 },
    { "z": 260, "x": 35, "elev": 9, "fairwayWidth": 32 },
    { "z": 410, "x": 20, "elev": 6, "fairwayWidth": 0 }
  ],
  "green": { "z": 410, "x": 20, "rx": 22, "rz": 18, "elev": 6 },
  "hazards": [
    { "type": "water", "shape": "ellipse", "x": -5, "z": 155, "rx": 45, "rz": 18 },
    { "type": "bunker", "shape": "ellipse", "x": 42, "z": 385, "rx": 16, "rz": 9 }
  ]
}
```

### 2. Browser Preview And Generator

Create a first-pass tool at `src/tools/course_model_editor/`. Initial version is complete as a standalone browser tool; open `src/tools/course_model_editor/index.html` directly.

Version 1 should not be a full editor yet. It should:

- load 3-4 hardcoded hole JSON examples
- show a top-down course layout
- show a C64-style perspective preview using the current camera model
- generate fairway strips, green polygons, water polygons, bunker polygons, and rough/base polygons
- display total polygon count and terrain-type counts
- support 50/75/100 polygon budget targets
- export debug JSON and C/Oscar64-friendly polygon arrays

Built details:

- four hardcoded examples: dogleg left carry, right bend crosswater, bunker ladder approach, and short coastal target
- `Generate Random` appends a bounded par 3/4/5 sample using conservative length, dogleg, elevation, green, water, bunker, and rough ranges
- compact model uses yards for `x`, `z`, and `elev`, with centerline stations and fairway width samples
- centerline station elevations can be edited directly, with quick flat/uphill/valley/rolling presets
- green and hazard elevations are synced from the centerline profile while preserving initial per-feature offsets
- generator emits deterministic painter-order polygons
- 50/75/100 budget targets adjust fairway segmentation, ellipse segment counts, rough inclusion, and hazard detail
- C export uses signed 12.4 fixed-point yards and terrain IDs for probe integration

### 3. Polygon Budget Enforcement

The generator should be responsible for budget control:

- preserve essential features first: fairway, green, water carry, major bunkers
- simplify distant outlines more aggressively than near-camera outlines
- remove nearly-collinear points
- reduce ellipse segment counts by distance and budget target
- drop or merge low-importance rough detail if over budget
- keep draw ordering/painter sorting deterministic

### 4. Elevation Strategy

Use simple 2.5D elevation before full terrain meshes:

- assign elevation to centerline stations and major features
- interpolate elevation along fairway strips
- use elevation only in projection at first
- defer green micro-slope/putting physics to a later dedicated model

### 5. C64 Output

Initial C64 output can be generated C arrays for probes. Binary packing can wait until the data shape stabilizes.

The first hardware target after the browser preview should be a standard-hires-only generated-hole probe that renders one exported hole using the existing turbo-wrapped polygon renderer. It should stay within current constraints: no AFLI, no REU, no split-screen, no tree stamps, and no golfer animation. Because CIA-timer probes taught that `conio`/`getch` can stop responding after timer use, any post-benchmark key cycling in this generated-hole PRG should use raw keyboard-matrix polling.

Built generated-hole PRG:

- source: `src/c64/game/generated_hole_standard_hires_probe.c`
- input: one high-detail dogleg-left draw-list export from `src/tools/course_model_editor/`, compacted into projected standard-hires quad records so the PRG fits below `$4000`
- render mode: standard hires only, existing `$4000` screen and `$6000` bitmap
- detail ladder: `100 / 200 / 300` polygons
- timing: raw CIA ticks, NTSC elapsed milliseconds/seconds, PAL frame estimate, NTSC frame estimate
- controls: raw keyboard-matrix polling to cycle visual/detail modes after timing
- purpose: decide whether the generator budget should remain `50-100`, expand toward `200-300` for a richer once-per-shot redraw, or support separate fast-preview and rich-redraw modes

Decision plan after hardware timings:

- If `300` turbo timing is comfortably fast, use 300 as the rich once-per-shot redraw target and make the extra polygons improve real course features rather than filler detail.
- If `200` is comfortable but `300` is marginal, use separate modes: about 100 polygons for fast preview/interaction and about 200 polygons for final redraws.
- If only `100` is comfortable, keep v1 course generation near the existing validated 50-100 range and prioritize better polygon selection, ordering, and shapes.
- After the budget decision, refine generator quality before adding new systems: green/apron outlines, hazard contours, dogleg-side rough, and per-hole camera presets.

### Prior REU Evidence from c64uos-simplified

The project at `C:\Users\marco\Desktop\C64u-Projects\c64uos-simplified` provides useful prior art. Its current version is Oscar64-based and does not use GEOS at runtime; `src/geos.h` and `src/geos_shim.c` are no-op compatibility shims. The active REU path in `src/helper_reu_spool.c` writes `$DF00-$DF0A` directly, using `$90` for STASH and `$91` for FETCH.

That project also records hardware-passing REU detect, round-trip, speed, IRQ, and screen-swap tests. For C64 Golf, this means REU access should be treated as a known-good pattern to port and retest in the golf memory/display layout, not as a brand-new unknown.

ReadyOS (`https://github.com/ReadyOS-C64/ReadyOs`) is also relevant. It is cc65-based rather than Oscar64-based, but it uses the same REU register model, recommends a 16MB REU, stashes/fetches a fixed `$1000-$C5FF` app window, manages 256 banks, and includes host-side verification for memory-map and REU contract drift. For C64 Golf, the main takeaway is architectural: add large-window DMA tests and a memory-map verifier early, before AFLI buffers and renderer state make collisions hard to diagnose.

For the detailed feasibility ladder, see `docs/feasibility_test_plan.md`.

---

## Phase 2: Key Subsystems (PLANNED)

**Goal:** Prove the subsystems that the game architecture depends on.

### 2A: Direct REU Helper Port
- **What to test:** Port the direct `$DF00-$DF0A` helper pattern from `c64uos-simplified` into the golf repo.
- **Why it matters:** The architecture depends on REU fetch/restore for sky, stamps, hole data, and background restore. Reusing the proven Oscar64 pattern lowers risk.
- **Key risks:** Golf's AFLI memory layout and 16MB bank plan may expose address, size, or timing issues not covered by the prior project.
- **Test:** Round-trip checksums at banks 0, 1, 15, and 255 using 256-byte, 1KB, 9KB, 16KB, and `$B600` transfer sizes. Record timing.

### 2A-2: Host Memory-Map Verifier
- **What to test:** Add a host-side script, inspired by ReadyOS verification, that checks C64 RAM windows and REU bank layout invariants.
- **Why it matters:** AFLI gameplay will need bitmap memory, 8 screen RAM banks, color/staging buffers, sprite data, code, stack, and REU helpers to coexist in 64KB.
- **Key risks:** Without explicit checks, a later code or asset change can silently overlap display memory or staging buffers.
- **Test:** Define the intended memory map in one spec file and fail validation if generated PRGs/maps collide with reserved ranges.

### 2B: AFLI Display Mode
- **What to test:** Set up AFLI mode (hires FLI) on C64U. Display a test image using 8 interleaved screen RAM banks with per-scanline color changes.
- **Why it matters:** The entire game view uses AFLI. If AFLI setup or the FLI raster interrupt doesn't work correctly, nothing else in the display pipeline works.
- **Key risks:** FLI bug handling (leftmost 24px), raster timing with C64U's turbo mode, memory layout for 8 screen RAM banks.
- **Test:** Write AFLI test .prg that displays a gradient pattern proving per-8x1-strip color changes work. Verify FLI bug is visible/handled.

### 2C: AFLI Polygon Rendering
- **What to test:** Render filled polygons INTO an AFLI bitmap (not standard hires). This requires the AFLI output wrapper that intercepts bitmap writes and updates the correct screen RAM bank.
- **Why it matters:** Phase 1 proved standard hires bitmap setup and 2D polygon filling, but not yet the 3D projection path. The game needs both the projection proof and the AFLI write wrapper. The wrapper is an identified gap in Oscar64's built-in libraries.
- **Key risks:** The AFLI wrapper must correctly map pixel writes to both bitmap AND the appropriate screen RAM bank. Performance overhead of the wrapper at 48MHz.
- **Test:** Render the same polygon scene from Phase 1 but in AFLI mode. Compare visual quality. Measure render time overhead vs standard hires.

### 2D: Sky Panorama from REU
- **What to test:** DMA-fetch a column-offset slice from a wide AFLI panorama stored in REU. Display it as the sky layer (top ~80 rows of screen).
- **Why it matters:** This is the sky rendering strategy — the player sees the sky scroll as they rotate aim direction.
- **Key risks:** DMA timing, correct column-offset calculation for arbitrary facing angles, seamless wrapping at panorama edges.
- **Test:** Store a test AFLI panorama in REU. Implement column-offset fetch. Allow joystick left/right to scroll the sky. Verify smooth scrolling with no visual artifacts.

### 2E: AFLI Asset Pipeline
- **What to test:** Generate a sky panorama image (AI or placeholder), convert with retropixels CLI to AFLI format, pack into REU image, DMA-fetch and display on C64U.
- **Why it matters:** Proves the full build pipeline from image to screen.
- **Key risks:** retropixels AFLI output format compatibility, reu_packer correctness, image quality after conversion.
- **Test:** End-to-end: PNG → retropixels → .afli → reu_packer → REU image → C64U display. Verify image looks correct.

### 2F: Bitmap-Stamped Trees
- **What to test:** Composite pre-drawn tree stamps onto an AFLI bitmap using masked blit. Test multiple distance-band sizes. Verify correct depth ordering (back-to-front compositing).
- **Why it matters:** Trees are bitmap stamps, not sprites. This is the vegetation rendering approach for the entire game.
- **Key risks:** Masked blit performance (many stamps at 48MHz), visual quality of stamps at different sizes, transparency handling in AFLI mode.
- **Test:** Render a ground polygon scene, then composite 10-15 tree stamps at various distances. Measure render time. Verify visual quality on C64U.

### 2G: Ground Polygon Fill Patterns
- **What to test:** Render ground polygons with terrain-specific fill patterns (dithered fairway, striped water, dotted bunker, etc.) in AFLI mode.
- **Why it matters:** Fill patterns are how we differentiate terrain types and add visual richness beyond Leaderboard's flat fills.
- **Key risks:** Pattern rendering in AFLI mode (patterns interact with the 2-color-per-strip constraint), visual quality of different dither densities.
- **Test:** Render a multi-terrain scene (fairway, rough, water, bunker, green) with distinct patterns. Verify each terrain is visually distinguishable on C64U.

### 2H: Performance Profiling
- **What to test:** Push the limits — how many polygons before render time becomes noticeable? How many tree stamps? What's the total render time for a realistic course view (sky + 20 polygons + 15 trees)?
- **Why it matters:** Establishes the polygon and tree budgets for the course generator.
- **Key risks:** Render time exceeding player tolerance (>1 second would be noticeable).
- **Test:** Profile with CIA timer at 48MHz. Test with increasing polygon counts (10, 20, 50, 100) and tree stamp counts (5, 10, 20, 30). Record timing data.

---

## Phase 3: Integration Proof (PLANNED)

**Goal:** Prove all layers work together on a single screen.

### 3A: Full Scene Integration
- **What to test:** AFLI sky panorama (DMA from REU) + ground polygons with fill patterns + bitmap-stamped trees + gameplay sprites (golfer, ball, flag) all on one screen simultaneously.
- **Why it matters:** Each subsystem proven in isolation must coexist without conflicts — raster timing, memory layout, sprite positioning, AFLI screen RAM banks.
- **Key risks:** AFLI FLI raster interrupt conflicting with sprite positioning, memory map collisions between AFLI screen RAM banks and sprite data, total memory footprint exceeding 64KB C64 RAM.
- **Test:** Build a complete single-hole demo view. Verify all layers visible and correct on C64U.

### 3B: Sprite Phase Transitions
- **What to test:** The sprite budget state machine — golfer bake/restore cycle, flag animation during aiming, ball sprite during flight, smooth transitions between phases.
- **Why it matters:** Sprites must transition cleanly between phases without visual glitches. The bake-into-bitmap / restore-from-REU pattern needs to work reliably with AFLI.
- **Key risks:** REU background restore under AFLI (8 screen RAM banks to restore, not just bitmap), timing of sprite enable/disable during phase transitions.
- **Test:** Implement a mock game loop: aiming → swing → ball flight → view transition. Verify no visual glitches during transitions on C64U.

### 3C: Course Generator → C64 Pipeline
- **What to test:** PC-side course generator produces hole data (polygon geometry + tree positions) → reu_packer builds REU image → C64U loads and renders a complete hole.
- **Why it matters:** The full build pipeline from course seed to playable hole display.
- **Key risks:** Data format compatibility, REU packing/addressing, generator producing valid polygon geometry.
- **Test:** Generate a single par-4 hole from a seed, build the REU image, load on C64U, verify the hole renders correctly.

---

## Phase 4+: Gameplay (FUTURE)

Not yet planned in detail. Will cover:
- Swing mechanic (power meter, timing)
- Ball physics (trajectory, wind, terrain effects)
- Putting (green slope visualization)
- Scoring and round management
- Multi-SID audio
- Multiple courses/biomes

---

## Testing Approach

**Automated checks:** Oscar64 compilation succeeds (exit code 0) for all .prg files.

**Hardware validation:** User deploys .prg files to C64 Ultimate via USB stick and reports visual results. Each phase produces a set of .prg files; user tests each and reports pass/fail.

**Performance benchmarks:** CIA timer measurements at both 1MHz and 48MHz. Recorded and tracked across phases to monitor performance budgets. New benchmarks should not bake in a PAL-only frame divisor; they should display raw ticks and elapsed time, plus PAL/NTSC frame estimates if helpful.

---

## Key Design Decisions Informing This Plan

1. **AFLI for gameplay view** — all subsystem testing in Phase 2+ targets AFLI mode
2. **Trees are bitmap stamps, not sprites** — Phase 2F tests this approach
3. **No sprite multiplexer needed** — simplifies Phase 2/3 significantly
4. **Static scene during ball flight** — ball sprite arcs across frozen bitmap
5. **Tee shots pre-rendered at build time** — Phase 2E pipeline handles this
6. **NUFLIX deferred to v2** — only AFLI and multicolor for v1
7. **retropixels CLI for AFLI conversion** — Phase 2E tests the pipeline
8. **Fill patterns for terrain texturing** — Phase 2G tests visual quality
