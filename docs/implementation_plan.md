# C64 Golf — Implementation Plan

*Phased development and testing plan for the C64U golf game.*

**Created:** April 2026
**Status:** Phase 1 standard-hires 3D pipeline validated on hardware; AFLI tiny REU bitmap bake/restore probe hardware-matched

---

## Overview

This document outlines the phased approach to building and validating the C64 Golf game. Each phase proves specific technical capabilities before building on them. All C64U-specific testing is performed on real hardware via USB deployment.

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
| AFLI display setup | 8 screen-bank synthetic per-scanline color proof | PROGRESSING: original `afli_probe.prg` and `afli_probe_asm.prg` flashed; direct rasterirq `$D011` slots are stable; badline-aligned sparse `$D018` switching is stable; split `$D018`/`$D011` slots are stable through 64 lines but fail at 65+ lines; compact `$D018`-only and constant-`$D011` kernels passed; fixed/loop-counter D011 phase probes only reduced artifacts; `afli_d011_d012sync_probe.prg` matched VICE and hardware; combined `afli_d011_d012sync_d018_probe.prg` also matched VICE and hardware; `afli_8bank_stripe_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_left_edge_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_overlay_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_gameplay_sprite_layout_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_phase_transition_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_sprite_animation_timing_probe.prg` passed VICE/analyzer and matched real C64U hardware; `afli_reu_bake_restore_probe.prg` passed tiny REU bitmap bake/restore over the compact AFLI + gameplay sprite baseline and matched real C64U hardware; `afli_reu_color_byte_restore_probe.prg` passed one-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_color_row_restore_probe.prg` passed four-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware; `afli_reu_color_8cell_row_restore_probe.prg` passed eight-cell staged AFLI screen-page/color-byte restore and matched real C64U hardware |
| 48MHz turbo mode | Turbo activates on C64U, measurable speedup, stable return to 1MHz | PASS on hardware via `turbo_probe.prg`; observed about 13x-14x after C64U menu set to `U64 Turbo Registers` |
| REU DMA | Stash/fetch round-trip works, multi-bank addressing, presence detection | PASS on hardware via `reu_test.prg` |

**Output:** foundation .prg files in `build/` for C64U hardware testing, plus targeted probes that isolate bitmap drawing and turbo behavior.

**Current feasibility note:** the local workspace now has Oscar64 v1.32.271 installed under `.tools/oscar64/oscar64/bin/oscar64.exe`, and the Phase 1 proof PRGs compile successfully.

**Hardware results reference:** detailed observations and lessons are captured in `docs/c64u_hardware_feasibility_reference.md`.

**Immediate follow-up:** Gate 0A is implemented and the compact AFLI/raster analyzer batch is the current visual ledger. The VICE screenshot analyzer lives at `src/tools/vice_screenshot_analyzer/analyze_vice_png.py`; it validated the calibrated `afli_kernel80_d011_only_probe.prg` failure capture and hardware-confirmed `afli_d011_d012sync_probe.prg`. The combined probe `afli_d011_d012sync_d018_probe.prg`, synthetic 8-screen-bank stripe probe, left-edge characterization probe, hardware-sprite overlay probe, static gameplay-layout probe, static sprite phase-transition probe, simple sprite animation timing probe, tiny REU bitmap bake/restore probe, one-cell staged AFLI color-byte restore probe, four-cell staged color-row restore probe, and eight-cell staged color-row restore probe all passed the 20M-cycle VICE/analyzer/diff workflow and matched real C64U hardware. The eight-cell probe `afli_reu_color_8cell_row_restore_probe.prg` was built from `afli_reu_color_row_restore_probe.c`, kept the same compact kernel and gameplay sprite animation baseline, retained the one-cell bitmap REU proof, copied row 6, cols 28-35 from all eight AFLI screen pages through ordinary RAM staging at `$3000`, STASHed/FETCHed that 64-byte staging buffer through REU, and CPU-copied restored bytes back to the eight live screen pages. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles; the analyzer retained 14 colors, avoided the calibrated wide black rectangle, had no likely shifted bands, kept the diff versus the four-cell staged baseline local/stable at `0.0613%` within `[128, 45, 159, 50]`, and real C64U hardware matched the visible VICE run. Next, scale only the staged screen-page/color-byte restore from an eight-cell row to a small 4x2-cell rectangle through ordinary RAM below `$4000`; keep the compact kernel, left-edge markers, sprite pointers, representative phases, sprite animation, and bitmap-cell REU proof unchanged. Do not STASH directly from live screen pages, because that caused a VICE drop to BASIC during bracketing; do not add full-region restore, sprite multiplexing, bitmap stamps, or tree logic yet. If the 4x2-cell rectangle passes, test combined bitmap plus screen-page restore for the same rectangle. Port a known-good PAL FLI/AFLI display kernel only if a later compact integration step reintroduces the wide rectangle, collapses to mostly monochrome output, or expands artifacts into repeated full-width bars. The standard-hires 3D pipeline now works on hardware: fixed 2D bitmap polygons, 3D projection, projected fills, terrain-shaped fills, vector labels, painter sorting, and camera/view setup have all passed.

**Next planned probe:** build `afli_reu_color_4x2_restore_probe.prg` from `src/c64/game/afli_reu_color_8cell_row_restore_probe.c`. Keep the exact compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative phases, sprite animation, and the one-cell bitmap REU bake/restore proof. Change only the staged AFLI screen-page/color-byte restore shape to a 4x2 visible-cell rectangle (`4 cols * 2 rows * 8 pages = 64 bytes`) staged through ordinary RAM below `$4000`. STASH/FETCH only the staging buffer through REU, never live AFLI screen pages. Build with `-dNUM_IRQS=4`, run VICE with `-reu -reusize 16384 -autostartprgmode 1`, capture at 20M cycles, analyze/diff before USB deployment, and proceed to combined bitmap plus screen-page restore only after VICE and real C64U hardware match.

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

**Performance benchmarks:** CIA timer measurements at both 1MHz and 48MHz. Recorded and tracked across phases to monitor performance budgets.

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
