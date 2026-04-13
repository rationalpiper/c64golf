# C64 Golf — Implementation Plan

*Phased development and testing plan for the C64U golf game.*

**Created:** April 2026
**Status:** Phase 1 In Progress

---

## Overview

This document outlines the phased approach to building and validating the C64 Golf game. Each phase proves specific technical capabilities before building on them. All C64U-specific testing is performed on real hardware via USB deployment.

---

## Phase 1: Foundation Proofs (CURRENT)

**Status:** Implementation complete, awaiting hardware validation

**Goal:** Prove that the core building blocks work individually.

| Test | What It Proves | Status |
|------|---------------|--------|
| Oscar64 toolchain | Compiler installed, produces working .prg | Built |
| 3D polygon rendering | vector3d.h + bitmap.h work, perspective projection, painter's algorithm | Built |
| 48MHz turbo mode | Turbo activates on C64U, measurable speedup, stable return to 1MHz | Built |
| REU DMA | Stash/fetch round-trip works, multi-bank addressing, presence detection | Built |

**Output:** 4 .prg files in build/ directory for C64U hardware testing.

---

## Phase 2: Key Subsystems (PLANNED)

**Goal:** Prove the subsystems that the game architecture depends on.

### 2A: AFLI Display Mode
- **What to test:** Set up AFLI mode (hires FLI) on C64U. Display a test image using 8 interleaved screen RAM banks with per-scanline color changes.
- **Why it matters:** The entire game view uses AFLI. If AFLI setup or the FLI raster interrupt doesn't work correctly, nothing else in the display pipeline works.
- **Key risks:** FLI bug handling (leftmost 24px), raster timing with C64U's turbo mode, memory layout for 8 screen RAM banks.
- **Test:** Write AFLI test .prg that displays a gradient pattern proving per-8x1-strip color changes work. Verify FLI bug is visible/handled.

### 2B: AFLI Polygon Rendering
- **What to test:** Render filled polygons INTO an AFLI bitmap (not standard hires). This requires the AFLI output wrapper that intercepts bitmap writes and updates the correct screen RAM bank.
- **Why it matters:** Phase 1 proved polygon rendering in standard hires. The game needs it in AFLI. The wrapper is an identified gap in Oscar64's built-in libraries.
- **Key risks:** The AFLI wrapper must correctly map pixel writes to both bitmap AND the appropriate screen RAM bank. Performance overhead of the wrapper at 48MHz.
- **Test:** Render the same polygon scene from Phase 1 but in AFLI mode. Compare visual quality. Measure render time overhead vs standard hires.

### 2C: Sky Panorama from REU
- **What to test:** DMA-fetch a column-offset slice from a wide AFLI panorama stored in REU. Display it as the sky layer (top ~80 rows of screen).
- **Why it matters:** This is the sky rendering strategy — the player sees the sky scroll as they rotate aim direction.
- **Key risks:** DMA timing, correct column-offset calculation for arbitrary facing angles, seamless wrapping at panorama edges.
- **Test:** Store a test AFLI panorama in REU. Implement column-offset fetch. Allow joystick left/right to scroll the sky. Verify smooth scrolling with no visual artifacts.

### 2D: AFLI Asset Pipeline
- **What to test:** Generate a sky panorama image (AI or placeholder), convert with retropixels CLI to AFLI format, pack into REU image, DMA-fetch and display on C64U.
- **Why it matters:** Proves the full build pipeline from image to screen.
- **Key risks:** retropixels AFLI output format compatibility, reu_packer correctness, image quality after conversion.
- **Test:** End-to-end: PNG → retropixels → .afli → reu_packer → REU image → C64U display. Verify image looks correct.

### 2E: Bitmap-Stamped Trees
- **What to test:** Composite pre-drawn tree stamps onto an AFLI bitmap using masked blit. Test multiple distance-band sizes. Verify correct depth ordering (back-to-front compositing).
- **Why it matters:** Trees are bitmap stamps, not sprites. This is the vegetation rendering approach for the entire game.
- **Key risks:** Masked blit performance (many stamps at 48MHz), visual quality of stamps at different sizes, transparency handling in AFLI mode.
- **Test:** Render a ground polygon scene, then composite 10-15 tree stamps at various distances. Measure render time. Verify visual quality on C64U.

### 2F: Ground Polygon Fill Patterns
- **What to test:** Render ground polygons with terrain-specific fill patterns (dithered fairway, striped water, dotted bunker, etc.) in AFLI mode.
- **Why it matters:** Fill patterns are how we differentiate terrain types and add visual richness beyond Leaderboard's flat fills.
- **Key risks:** Pattern rendering in AFLI mode (patterns interact with the 2-color-per-strip constraint), visual quality of different dither densities.
- **Test:** Render a multi-terrain scene (fairway, rough, water, bunker, green) with distinct patterns. Verify each terrain is visually distinguishable on C64U.

### 2G: Performance Profiling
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
2. **Trees are bitmap stamps, not sprites** — Phase 2E tests this approach
3. **No sprite multiplexer needed** — simplifies Phase 2/3 significantly
4. **Static scene during ball flight** — ball sprite arcs across frozen bitmap
5. **Tee shots pre-rendered at build time** — Phase 2D pipeline handles this
6. **NUFLIX deferred to v2** — only AFLI and multicolor for v1
7. **retropixels CLI for AFLI conversion** — Phase 2D tests the pipeline
8. **Fill patterns for terrain texturing** — Phase 2F tests visual quality
