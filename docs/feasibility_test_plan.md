# C64 Golf Feasibility Test Plan

**Created:** April 2026  
**Status:** Active

This plan tests whether the current C64 Golf architecture is practical on real Ultimate 64 hardware. The goal is not to build gameplay yet; it is to prove or falsify the risky assumptions in the smallest useful steps.

For the running hardware-results ledger, see `docs/c64u_hardware_feasibility_reference.md`.

Expected-screen SVG mockups are retired for low-level raster/AFLI diagnostics because they did not match observed hardware behavior. Use VICE screenshots, hardware observations, and concrete stability/artifact notes as the visual baseline instead.

Near-term AFLI diagnostics should add a host-side VICE screenshot analyzer. It should scan captured PNG output from top-left to bottom-right, record the exact color at each pixel, and summarize the image into measurable facts: palette, per-row color runs, large rectangle bounding boxes, horizontal/vertical bar locations, shifted bands, and screenshot-to-screenshot diffs. Use this tool to inspect VICE output before asking for additional C64U hardware runs.

## What We Know Now

- Oscar64 v1.32.271 is available locally at `.tools/oscar64/oscar64/bin/oscar64.exe`.
- NTSC is the primary target for v1. The standard-hires ground renderer is expected to work on both NTSC and PAL because it is not raster-timed, but timing probes must stop treating PAL frame counts as the only unit. Future performance probes should display raw CIA ticks and elapsed milliseconds/seconds, with PAL and NTSC frame estimates shown separately when useful. Raster-timed features such as AFLI, split-screen sky/horizon bands, stable raster IRQs, and badline-sensitive effects require separate PAL and NTSC validation before becoming gameplay dependencies.
- Current proof programs compile successfully into `build/`:
  - `hello_test.prg`
  - `polygon_test.prg`
  - `turbo_test.prg`
  - `reu_test.prg`
  - `bitmap_probe.prg`
  - `turbo_probe.prg`
  - `projection_probe.prg`
  - `filled_projection_probe.prg`
  - `terrain_probe.prg`
  - `terrain_landmark_probe.prg`
  - `painter_sort_probe.prg`
  - `camera_view_probe.prg`
  - `afli_probe.prg`
  - `afli_probe_asm.prg`
  - `fli_window_irq_probe.prg`
  - `rasterirq_bitmap_bars_probe.prg`
  - `fli_d011_only_irq_probe.prg`
  - `fli_d011_slots_probe.prg`
  - `fli_d011_d018_slots_probe.prg`
  - `d018_sparse_slots_probe.prg`
  - `d018_preline_slots_probe.prg`
  - `d018_badline_aligned_probe.prg`
  - `afli_split_slots_probe.prg`
  - `afli_split16_slots_probe.prg`
  - `afli_split32_slots_probe.prg`
  - `afli_split32_slots_probe_wide.prg`
  - `afli_split64_slots_probe.prg`
  - `afli_split80_slots_probe.prg`
  - `afli_split72_slots_probe.prg`
  - `afli_split68_slots_probe.prg`
  - `afli_split80_pre128_probe.prg`
  - `afli_split66_slots_probe.prg`
  - `afli_split65_slots_probe.prg`
  - `afli_kernel80_irq_probe.prg`
  - `afli_kernel80_d018_only_probe.prg`
  - `afli_kernel80_d011_only_probe.prg`
  - `afli_kernel80_d011_const_probe.prg`
  - `afli_kernel80_d011_phase3_probe.prg`
  - `afli_kernel32_d011_phase3_probe.prg`
  - `afli_kernel32_d011_early_probe.prg`
  - `afli_kernel32_d011_latched_probe.prg`
  - `afli_d011_phase_sweep_probe.prg`
  - `afli_d011_phase_blocks_probe.prg`
  - `afli_d011_phase_color_rows_probe.prg`
  - `afli_d011_d012sync_probe.prg`
  - `multi_hole_standard_hires_probe.prg`
  - `standard_hires_detail_timing_probe.prg`
  - `standard_hires_perspective_refinement_probe.prg`
  - `standard_hires_golfer_scale_probe.prg`
- `C:\Users\marco\Desktop\C64u-Projects\c64uos-simplified` is useful prior art. Its current version is Oscar64-based and does not depend on GEOS at runtime.
- In that project, `src/geos.h` and `src/geos_shim.c` provide no-op compatibility wrappers, while `src/helper_reu_spool.c` performs direct REU register access at `$DF00-$DF0A`.
- The known-good REU command pattern is:
  - `$90` = STASH, C64 RAM to REU
  - `$91` = FETCH, REU to C64 RAM
  - `$DF02-$DF03` = C64 address
  - `$DF04-$DF06` = 24-bit REU address
  - `$DF07-$DF08` = transfer length
  - `$DF01` = command trigger
- The simplified C64U OS project records hardware-passing REU detect, round-trip, speed, IRQ, and screen-swap tests. This makes direct REU use a known-good Oscar64 pattern to port into golf.
- `https://github.com/ReadyOS-C64/ReadyOs` provides additional large-scale REU prior art. It is cc65-based rather than Oscar64-based, so it is not a direct code source, but its runtime design is highly relevant:
  - ReadyOS recommends a 16MB REU and treats it as the center of the runtime model.
  - It uses a fixed app window, `$1000-$C5FF`, and stashes/fetches that `$B600` byte region through the REU for app switching.
  - Its `src/lib/reu_mgr_dma.c` uses direct `$DF01-$DF08` register writes with `$90` STASH and `$91` FETCH.
  - Its `src/shim/reu.s` documents the full `$DF00-$DF0A` REU register block plus SWAP `$92` and VERIFY `$93`.
  - Its `verify.py` and `build_support/verify_memory_map.py` show a useful pattern for enforcing memory-map and REU contract invariants from the host side.

## Main Feasibility Risks

1. **Ultimate 64 dependency:** the 48MHz `$D031` turbo assumption is Ultimate 64-specific. If v1 depends on turbo for fast redraws, v1 should target Ultimate 64 first.
2. **AFLI display reliability:** the raster setup, FLI bug handling, screen-bank switching, and sprite coexistence must work on hardware.
3. **AFLI render mapping:** polygon fills and bitmap stamps must update both bitmap memory and the correct AFLI screen/color data.
4. **REU plus AFLI integration:** REU fetch/restore must move complete AFLI regions, not just bitmap bytes.
5. **Performance budget:** real scene redraws need timing data for polygons, stamps, sky fetches, and background restores.
6. **Asset format risk:** retropixels AFLI output and the planned REU packing format must match what the runtime display code expects.
7. **Memory-map contract drift:** as the renderer grows, C64 RAM can quietly collide with AFLI buffers, sprite data, REU staging buffers, or resident routines. ReadyOS handles this with explicit memory-window verification; golf should do the same before integration.

## Feasibility Gates

### Gate 0: Foundation PRGs

**Status:** PARTIAL PASS / FOLLOW-UP REQUIRED

**Purpose:** confirm the local toolchain output runs on the target hardware.

**Tests:**
- Run `hello_test.prg`.
- Run `polygon_test.prg`.
- Run `turbo_test.prg`.
- Run `reu_test.prg`.

**Pass criteria:**
- PRGs load and start cleanly from USB or Ultimate menu.
- Polygon proof visibly renders.
- Turbo proof shows a clear speed difference and returns safely to 1MHz.
- REU proof passes detection, round-trip, and bank addressing checks.

**Hardware results as of April 30, 2026:**

| Probe | Result | Notes |
|---|---|---|
| `hello_test.prg` | PASS | Ran, accepted keypress, returned to BASIC. Cyan `READY.` after exit is expected. |
| `reu_test.prg` | PASS | User reported REU test passed. |
| `bitmap_probe.prg` | PASS | Drew fixed 2D bitmap shapes and intentionally stayed on screen. Confirms hires bitmap + 2D polygon fill. |
| `turbo_probe.prg` | PASS | After setting C64U Turbo Control to `U64 Turbo Registers`, software turbo via `$D031` measured about `13x-14x` across repeated runs. |
| `projection_probe.prg` | PASS | Drew a 3D line drawing on hardware. User noted the two horizontal bars above/below the box were asymmetric, extending farther left than right. |
| `filled_projection_probe.prg` | PASS | Drew three filled projected rectangles. User noted two thinner bars near top/bottom, a larger filled middle rectangle, and that the larger middle rectangle was somewhat to the right of the other two. |
| `terrain_probe.prg` | PARTIAL PASS | User reported the hardware output was close to the intended terrain layout. |
| `terrain_landmark_probe.prg` first build | PARTIAL/FAIL | Crosses rendered, but letter labels did not; user saw a plus and a one-cell solid white rectangle where labels should be. User also saw a long one-row white bar at the top extending farther left than right. Rebuilt with no text rendering and vector-drawn letters. |
| `terrain_landmark_probe.prg` vector-label build | PASS | User saw all six labels: `L`, `G`, `R`, `W`, `F`, and `B`. |
| `terrain_landmark_probe.prg` calibration check | PASS | User confirmed the labels were in the expected regions and the guide lines were usable. |
| `painter_sort_probe.prg` first build | PARTIAL | User saw `+B` right and likely `+W` left; did not see `F`; the expected visual reference made `G` hard/missing. Fairway shape seemed correctly rendered. Rebuilt with black backing boxes behind vector labels. |
| `painter_sort_probe.prg` green/black build | PASS | User reported it worked and saw `G` plus `WFB`. Painter-sorted overlapping terrain shapes are visible. |
| `camera_view_probe.prg` | PASS | User reported it worked. Manual camera/view matrix terrain rendering is hardware-validated in standard hires diagnostic mode. |
| `afli_probe.prg` | FAIL / INFORMATIVE | User saw very fast flashing and a thick horizontal line scrolling top-to-bottom repeatedly. This points to unstable C-loop raster timing rather than a final AFLI verdict. |
| `afli_probe_asm.prg` | FAIL / INFORMATIVE | User reported a similar result to `afli_probe.prg`: fast flashing and a thick horizontal line scrolling top-to-bottom repeatedly. Inline assembly alone did not fix the FLI/AFLI raster timing. |
| `fli_window_irq_probe.prg` | FAIL / INFORMATIVE | User reported it still flashed, but the black vertical bar on the left was visible and the moving horizontal line stayed confined to a range in the upper half. |
| `rasterirq_bitmap_bars_probe.prg` | PARTIAL PASS / MOCKUP WRONG | User reported central horizontal white/black bars of different thicknesses, color bands thicker on the left/right sides, and slight flashing in roughly the far-left 8-pixel vertical column where colors met. It did not show the earlier full-screen flashing. |
| `fli_d011_only_irq_probe.prg` | FAIL / INFORMATIVE | User saw many vertical black lines as in the mockup, but many more flashing colored horizontal bands from top to bottom. Also saw a small white rectangle moving within a small range in the upper-left portion of the screen. |
| `fli_d011_slots_probe.prg` | PASS / MOCKUP WRONG | User reported this was the first probe without flashing, scrolling, or similar instability. It showed colored horizontal bars from top to bottom and regular vertical black bars, but not exactly like the mockup. |
| `fli_d011_d018_slots_probe.prg` | FAIL / CRASH | User reported it crashed straight to BASIC `READY.`. Dense combined `$D011+$D018` slots are unsafe as written. |
| `d018_sparse_slots_probe.prg` | PASS / VISUAL OFFSETS | User reported the screen was stable. It did not match the mockup: a very thin horizontal line appeared on top of a large black column, and wide horizontal color bands on the right side were slightly offset. |
| `d018_preline_slots_probe.prg` | PARTIAL / OFFSET PERSISTS | User reported flashing on the lower edge of each color band on the left side. The color bands on the right side were stable but still offset. |
| `d018_badline_aligned_probe.prg` | PASS / MINOR EDGE ARTIFACT | User reported it was stable with no flashing and seemed expected. Only noted the top white horizontal band missing what looked like one pixel at the left margin, filled by the brown border above. |
| `afli_split_slots_probe.prg` | PASS / MOCKUP WRONG | User reported it was completely stable with no flashing. The mockup did not match; user saw two horizontal rows of colored squares and a short right-margin bar. User felt it may have been correct. |
| `afli_split16_slots_probe.prg` | PASS | User reported it was stable and looked correct. Saw four horizontal bars, each a single row of cells with different colored squares, plus one short right-side bar with a few black/red squares. |
| `afli_split32_slots_probe.prg` | INVALID / INFORMATIVE | User reported it looked identical or nearly identical to the 16-line probe. Map review showed Oscar64's compiled `rasterirq.c` still used default 16-slot scheduler arrays, so the extra slots were not validly scheduled. |
| `afli_split32_slots_probe_wide.prg` | PASS / MINOR OFFSETS | Corrected rebuild of `afli_split32_slots_probe.c` using Oscar64 `-dNUM_IRQS=66`. User reported it was completely stable and almost perfect, with only a few very minor one-pixel-tall possible offsets roughly 8 pixels wide. |
| `afli_split64_slots_probe.prg` | PASS / MINOR OFFSETS | User reported it was completely stable, with only a tiny local artifact roughly 3 pixels tall by 8 pixels wide where a color row appeared to start inside another. |
| `afli_split80_slots_probe.prg` | STABLE / NO RASTER COLOR | User reported it was completely stable, but showed only white and black vertical bars with no color at all. This likely exceeded the practical scaling limit of one rasterirq slot per register write. |
| `afli_split72_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported a brief flash of some colors, then stable black and white vertical bars of different widths. |
| `afli_split68_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported it looked identical to the 72-line result: brief flash with some color, then stable black and white vertical lines. This points to raster high-bit handling because the first failing cleanup row is at raster 128. |
| `afli_split80_pre128_probe.prg` | STABLE / COLOR FLASH THEN CYAN-MONOCHROME | User reported a brief flash of color, then stable black/cyan vertical lines capped by a thin black horizontal line near the top. This shows the 80-line failure is not only the raster-128 high-bit boundary. |
| `afli_split66_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported a flash of color, then stable black and white vertical lines of different widths. This confirms the practical scheduler limit is below 134 active slots. |
| `afli_split65_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported the same exact result as 66 lines: a flash of color, then stable black and white vertical lines of different widths. This pins the split-slot scheduler ceiling at the passing 64-line/130-active-slot case. |
| `afli_kernel80_irq_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was completely stable, but vertical lines were interrupted by a very large black rectangle in the upper half of the screen. |
| `afli_kernel80_d018_only_probe.prg` | PASS / MINOR TOP MARKER | User reported it was completely stable. Only noticed a very thin horizontal dark-grey bar capping the top of the vertical lines, likely the probe's marker IRQ. |
| `afli_kernel80_d011_only_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was completely stable and the big black rectangle again appeared in the upper half. This confirms the rectangle is caused by the compact `$D011` path. |
| `afli_kernel80_d011_const_probe.prg` | PASS / MINOR TOP LINE | User reported it was stable, the black rectangle was gone, and it looked correct. Vertical lines were capped by a thin horizontal black line. |
| `afli_kernel80_d011_phase3_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was stable, but the black rectangle in the upper half returned. |
| `afli_kernel32_d011_phase3_probe.prg` | STABLE / SHORT BLACK RECTANGLE | User reported it was completely stable with a black rectangle, but the rectangle was only half the prior height: a wide black horizontal bar toward the top of the screen. |
| `afli_kernel32_d011_early_probe.prg` | STABLE / BLACK RECTANGLE, NO BARS | User reported it was stable but missing horizontal color bars, with a blue border interrupted by a wide black rectangle toward the top and white/black vertical lines beneath the rectangle. |
| `afli_kernel32_d011_latched_probe.prg` | STABLE / MEDIUM BLACK RECTANGLE, NO BARS | User reported it was stable but had no horizontal color bands: a medium horizontal black rectangle toward the top, blue border interrupted by the black rectangle and below it, then white/black vertical lines of varied width. |
| `afli_d011_phase_sweep_probe.prg` | STABLE / SMALL BLACK RECTANGLE | User reported it was stable, with horizontal rows of a few different colors on the left and right outside the center area, white/black vertical lines in the center, and a black rectangle about 3 rows high toward the top. |
| `afli_d011_phase_blocks_probe.prg` | STABLE / FIVE SMALL BLACK BARS | User reported it was stable with five black horizontal bars: three one row high and two two rows high. Center area was black/white vertical lines interrupted by the five bars, with color bands outside toward the top, slight offsets, and two small grey rectangles in the upper half. |
| `afli_d011_phase_color_rows_probe.prg` | STABLE / MANY ONE-ROW BLACK BARS | User reported several one-row black horizontal bars across the middle. The middle had colored rows and some white. Left/right horizontal color bands had slight rapid one-pixel edge shifts. |
| `afli_d011_d012sync_probe.prg` | STABLE / MATCHES VICE | VICE capture and real C64U hardware matched. The D012-derived `$D011` path avoided the calibrated wide black rectangle while keeping colored AFLI-like bands/blocks and vertical bar structure. |
| `afli_d011_d012sync_d018_probe.prg` | STABLE / MATCHES VICE | Combined D012-derived `$D011` timing with compact `$D018` switching. VICE 20M analyzer found no calibrated wide black rectangle, retained 14 colors and useful AFLI-like bands/blocks, and real C64U hardware matched the VICE window exactly by user report. |
| `afli_8bank_stripe_probe.prg` | STABLE / MATCHES VICE | Synthetic 8-screen-bank stripe probe using the confirmed compact kernel. VICE 20M analyzer retained 14 colors, low black coverage, no likely shifted bands, and no calibrated wide black rectangle. User compared hardware to the open VICE window and reported it looked identical. |
| `afli_left_edge_probe.prg` | STABLE / MATCHES VICE | Left-edge FLI/artifact characterization probe using the same compact kernel. VICE 20M analyzer retained 14 colors, found no likely shifted bands, and did not reproduce the calibrated wide black rectangle. User compared hardware to the open VICE window and reported it looked identical. |
| `afli_sprite_overlay_probe.prg` | STABLE / MATCHES VICE | Hardware-sprite overlay probe using the left-edge compact-kernel baseline. VICE 20M analyzer retained 15 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_left_edge_probe_20m.png` to the sprite area. User compared hardware to the open VICE window and reported it looked identical. |
| `afli_gameplay_sprite_layout_probe.prg` | STABLE / MATCHES VICE | Static gameplay-layout sprite probe using the same compact kernel and left-edge marker content. VICE 20M analyzer retained 15 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_sprite_overlay_probe_20m.png` to the gameplay sprite layout area. User compared hardware to the open VICE window and reported it looked identical. |
| `afli_sprite_phase_transition_probe.prg` | STABLE / MATCHES VICE | Static sprite phase-transition probe using the same compact kernel, left-edge marker content, and valid sprite pointers across all eight AFLI screen RAM pages. VICE 20M analyzer retained 15 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_gameplay_sprite_layout_probe_20m.png` to the sprite state area. User compared hardware to the open VICE window and reported it looked identical. |
| `afli_sprite_animation_timing_probe.prg` | STABLE / MATCHES VICE | Simple sprite animation timing probe using the same compact kernel, left-edge marker content, and valid sprite pointers across all eight AFLI screen RAM pages. Final passing build keeps sprite data stable and animates via sprite position/color updates with a `$D011` raster-high-bit frame wait. VICE 20M analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_sprite_phase_transition_probe_20m.png` to `[95, 83, 291, 174]`. User saw movement in VICE and confirmed the same build worked on real C64U hardware. |
| `afli_reu_bake_restore_probe.prg` | STABLE / MATCHES VICE | Tiny REU-backed bitmap bake/restore probe built from `afli_sprite_animation_timing_probe.c`. It keeps the same compact kernel, left-edge marker content, valid sprite pointers, representative gameplay phases, and sprite position/color animation, then stashes one 8-byte bitmap cell to REU and fetches it back after drawing a local baked marker. VICE ran with `-reu -reusize 16384` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_sprite_animation_timing_probe_20m.png` to `0.9622%` of pixels within `[95, 45, 167, 173]`. User confirmed the visible VICE run and real C64U hardware run worked. Full AFLI screen-page/color-byte restore remains a follow-up. |
| `afli_reu_color_byte_restore_probe.prg` | STABLE / MATCHES VICE | One-cell staged AFLI screen-page/color-byte restore probe built from `afli_reu_bake_restore_probe.c`. It keeps the same compact kernel, left-edge marker content, valid sprite pointers, representative gameplay phases, sprite position/color animation, and one-cell bitmap REU bake/restore. It copies one visible cell's eight AFLI screen-page color bytes into ordinary RAM at `$3000`, STASHes that contiguous staging buffer to REU, overwrites the live bytes with a local color marker, FETCHes back to staging, and CPU-copies the restored bytes back to the eight live screen pages. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_reu_bake_restore_probe_20m.png` to `0.7008%` of pixels within `[91, 45, 167, 173]`. User compared hardware to the visible VICE run and reported it was identical. |
| `afli_reu_color_row_restore_probe.prg` | STABLE / MATCHES VICE | Four-cell staged AFLI screen-page/color-byte restore probe built from `afli_reu_color_byte_restore_probe.c`. It keeps the exact compact kernel, left-edge marker content, valid sprite pointers, representative gameplay phases, sprite position/color animation, and one-cell bitmap REU bake/restore. It copies row 6, cols 28-31 from all eight AFLI screen pages into ordinary RAM at `$3000`, STASHes/FETCHes that contiguous 32-byte staging buffer through REU, and CPU-copies restored bytes back to live screen pages. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_reu_color_byte_restore_probe_20m.png` to `1.2714%` of pixels within `[91, 45, 167, 173]`. User compared hardware to the visible VICE run and reported it was identical. |
| `afli_reu_color_8cell_row_restore_probe.prg` | STABLE / MATCHES VICE | Eight-cell staged AFLI screen-page/color-byte restore probe built from `afli_reu_color_row_restore_probe.c`. It keeps the exact compact kernel, left-edge marker content, valid sprite pointers, representative gameplay phases, sprite position/color animation, and one-cell bitmap REU bake/restore. It copies row 6, cols 28-35 from all eight AFLI screen pages into ordinary RAM at `$3000`, STASHes/FETCHes that contiguous 64-byte staging buffer through REU, and CPU-copies restored bytes back to live screen pages. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and localized the diff versus `afli_reu_color_row_restore_probe_20m.png` to `0.0613%` of pixels within `[128, 45, 159, 50]`. User compared hardware to the visible VICE run and reported it worked. |
| `afli_reu_color_4x2_restore_probe.prg` | STABLE / MATCHES VICE | 4x2-cell staged AFLI screen-page/color-byte restore probe built from `afli_reu_color_8cell_row_restore_probe.c`. It keeps the exact compact kernel, left-edge marker content, valid sprite pointers, representative gameplay phases, sprite position/color animation, and one-cell bitmap REU bake/restore. It copies row 6, cols 28-31 across two visible rows from all eight AFLI screen pages into ordinary RAM at `$3000`, STASHes/FETCHes that contiguous 64-byte staging buffer through REU, and CPU-copies restored bytes back to live screen pages. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and diffed `0.0%` versus `afli_reu_color_8cell_row_restore_probe_20m.png`. User compared hardware to the visible VICE run and reported it was identical. |
| `afli_reu_4x2_bitmap_color_restore_probe.prg` | STABLE / VICE ACCEPTED | Combined 4x2 bitmap plus staged AFLI screen-page/color-byte restore probe built from `afli_reu_color_4x2_restore_probe.c`. It keeps the compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, one-cell bitmap REU proof, and staged 4x2 color restore at `$3000`. It adds only the matching bitmap bytes for row 6, cols 28-31 across two visible rows through a separate ordinary-RAM staging buffer at `$3100`; REU STASH/FETCH touches only staging buffers. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 14 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and diffed `0.1149%` versus `afli_reu_color_4x2_restore_probe_20m.png`, bounded to `[56, 84, 71, 99]`. User inspected the visible VICE run and reported it looked correct. Because repeated prior probes matched real C64U hardware, same-pattern staged restore scaling no longer requires a hardware retest unless a significant hardware interaction factor changes. |
| `afli_reu_4x2_bitmap_color_simple_probe.prg` | STABLE / VICE ACCEPTED | Simplified combined 4x2 bitmap plus staged AFLI screen-page/color-byte restore probe built from `afli_reu_4x2_bitmap_color_restore_probe.c`. It keeps the exact compact kernel, the same row 6 / cols 28-31 / two-visible-row rectangle, color staging at `$3000`, bitmap staging at `$3100`, and ordinary-RAM-only REU STASH/FETCH. It removes the busy left-edge stress scene and sprite motion, preserves valid sprite pointers across all eight screen pages, and disables sprites. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 15 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and a repeat 20M capture diffed `0.0%`. User inspected live VICE and noted slight top flicker plus a stable offset at the bottom of a grey guide column; both are outside the restore target and are treated as benign but visually distracting. |
| `afli_reu_4x2_bitmap_color_cleanup_probe.prg` | STABLE / VISUAL CLEANUP INCOMPLETE | Grey-column cleanup probe built from `afli_reu_4x2_bitmap_color_simple_probe.c`. It kept the compact D012-derived `$D011` plus `$D018` kernel shape, the same 4x2 restore rectangle at row 6 / cols 28-31 / two visible rows, color staging at `$3000`, bitmap staging at `$3100`, REU addresses `$020100` and `$020200`, and ordinary-RAM-only REU STASH/FETCH. It disabled sprites, used blank valid sprite pointers across all eight AFLI screen pages, cleared bitmap/screen/color/guard memory, and left only the cyan/red temporary-marker sample plus the restored target. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained 6 colors, found no likely shifted bands, did not reproduce the calibrated wide black rectangle, and repeat-captured with `0.0%` diff. By eye and by analyzer, two light-grey vertical regions remained, so the cleanup did not meet the "no distracting grey guide-column offset" criterion. |
| `polygon_test.prg` | FAIL/PARTIAL | Original crashed due `$2000` bitmap overlap; after moving to `$4000/$6000`, it no longer crashed but rendered only a rectangle. Need simpler 3D projection probe. |
| `turbo_test.prg` | SUPERSEDED | Combined polygon/turbo test was too entangled. Use `turbo_probe.prg` for turbo and a future 3D probe for rendering. |

**Lessons learned:**

- Do not place proof bitmaps at `$2000` unless the `.map` file proves the PRG ends below it.
- Current standalone hires proof convention is screen `$4000`, bitmap `$6000`, VIC bank 1.
- C64U software turbo requires the menu setting `Turbo Control: U64 Turbo Registers` for `$D031` tests.
- Use isolated probes first: text-only turbo, 2D bitmap, then 3D projection, then filled 3D polygons.

**Completed projection PRG:**

- `projection_probe.prg`
- Expected visual result: title text, centered crosshair, a large near rectangle connected to a smaller far rectangle, and several projected point crosses.
- Hardware result: PASS, with a minor horizontal asymmetry to track.
- Next rendering step: filled projected polygons with the same simple view-space coordinates.

**Completed filled projection PRG:**

- `filled_projection_probe.prg`
- Expected visual result: title text, three filled projected quads, and outline/depth guide lines.
- Hardware result: PASS. It validated the bridge between projected coordinates and `bm_polygon_fill()`.
- Next rendering step: golf-like terrain trapezoids without the old custom camera/view matrix.

**Completed terrain PRG:**

- `terrain_probe.prg`
- Expected visual result: a rough/background trapezoid, a narrowing fairway wedge, a small green near the horizon, and water/bunker side patches.
- Hardware result: PARTIAL PASS / close visual match.
- Next rendering step: add labels or simpler landmark geometry for unambiguous visual comparison, then reintroduce painter sorting with terrain-like shapes.

**Next PRG to run:**

- `terrain_landmark_probe.prg`
- Expected visual result: same rough/fairway/green/water/bunker layout, plus center/horizon reference lines and vector-drawn labels `F`, `G`, `W`, `B`, `L`, `R`. There should be no title/footer text and no long top text bar.
- Current build uses vector-drawn line letters, no `bm_put_string()` calls, and screen RAM at `$5000`.
- Label visibility result: PASS; all six labels appeared.
- Calibration result: PASS; labels and guide lines were usable.
- Next rendering step: painter-sorting terrain probe with overlapping terrain-like shapes, still using view-space coordinates.

**Next PRG to run:**

- `painter_sort_probe.prg`
- Expected visual result: overlapping rough/fairway/water/bunker/green shapes sorted back-to-front, with labels `F`, `G`, `W`, and `B`.
- Current build uses green foreground on black background and black backing boxes behind the vector labels.
- The source intentionally stores polygons in a scrambled order; the sorted hardware image should match the intended sorted terrain layout rather than the source order.
- Hardware result: PASS, with label spacing/clustering still worth tracking.
- Next rendering step: reintroduce camera/view matrix setup while keeping painter-sorted terrain and green/black diagnostic output.

**Next PRG to run:**

- `camera_view_probe.prg`
- Expected visual result: similar green/black sorted terrain view, but generated from world-space terrain transformed through a manual camera/view matrix before projection.
- The probe avoids matrix-combine ambiguity by transforming world points through the view matrix first, then projecting.
- Hardware result: PASS.
- Next rendering step: AFLI display proof with a synthetic color-band/gradient screen before attempting AFLI terrain rendering.

**Current AFLI debug status:**

- `afli_probe.prg` and `afli_probe_asm.prg` both failed with a similar visible symptom: fast flashing plus a thick horizontal line scrolling from top to bottom and repeating.
- Both probes attempted a synthetic FLI/AFLI stripe screen using 8 screen RAM pages at `$4000,$4400,...,$5C00` and bitmap RAM at `$6000`.
- The intended result was thin one-pixel horizontal color stripes with black vertical divider columns; the retired SVG mockups did not prove useful for judging this AFLI behavior.
- `fli_window_irq_probe.prg` narrowed the failure but did not fix it: the left black bar was visible, and the moving band stayed in the upper half rather than scrolling through the full screen.
- `rasterirq_bitmap_bars_probe.prg` showed the mockup was not accurate for standard hires bitmap border/background changes, but it did not reproduce the prior full-screen flashing. Treat Oscar64 rasterirq as broadly alive and keep the left-edge shimmer as a timing artifact to track.
- `fli_d011_only_irq_probe.prg` still flashed and showed a small moving upper-left rectangle. The likely failure is the unbounded exact-raster wait inside the IRQ callout: if the target line is missed, the ISR waits almost a full frame and disrupts the display.
- `fli_d011_slots_probe.prg` passed the key stability criterion: no flashing, no scrolling, and no moving upper-left rectangle. The mockup was inaccurate because the whole-screen horizontal banding is acceptable for this diagnostic.
- `fli_d011_d018_slots_probe.prg` crashed straight to BASIC `READY.`, so dense combined `$D011+$D018` direct slots are unsafe as written.
- `d018_sparse_slots_probe.prg` proved sparse `$D018` switching is safe and does not crash, but the right-side color bands were offset. This likely means `$D018` was changed during a visible raster line.
- `d018_preline_slots_probe.prg` kept the right side stable but still offset and introduced left-edge flashing on color-band lower edges.
- `d018_badline_aligned_probe.prg` passed with only a tiny left-edge artifact, confirming badline-aligned sparse `$D018` writes are stable.
- `afli_split_slots_probe.prg` passed the key stability criteria over eight AFLI-like test lines, even though the mockup was inaccurate.
- `afli_split16_slots_probe.prg` passed and looked correct, confirming the split-slot timing scales to 16 AFLI-like lines.
- The first `afli_split32_slots_probe.prg` build was invalid: the source-level `#define NUM_IRQS 66` did not propagate into Oscar64's separately compiled `rasterirq.c`, so the scheduler tables stayed at 16 slots.
- `afli_split32_slots_probe_wide.prg` passed the real 32-line scheduler stress test: it was stable and only showed very minor possible row offsets.
- `afli_split64_slots_probe.prg` passed with complete stability and only a tiny local row/color artifact.
- `afli_split80_slots_probe.prg` stayed completely stable but lost all raster-scheduled color, implying the many-slot scheduler method reached a practical scaling limit before the planned 80-line sky height.
- `afli_split72_slots_probe.prg` briefly flashed color, then settled into stable monochrome vertical bars.
- `afli_split68_slots_probe.prg` behaved the same way, which points to raster high-bit handling rather than slot count alone: the first failed cleanup rows are at raster 128+.
- Oscar64's current rasterirq implementation clears `$D011` bit 7 and schedules by writing only `$D012`, so tests that need rows 128+ require a different schedule model or a custom high-bit-aware kernel.
- `afli_split80_pre128_probe.prg` also failed into stable monochrome/cyan after a color flash, so the 80-line issue is not only raster high-bit handling.
- `afli_split66_slots_probe.prg` also failed into stable monochrome after a color flash, so 134 active slots is beyond the practical limit of this one-slot-per-register-write approach.
- `afli_split65_slots_probe.prg` failed the same way as 66 lines, so the practical split-slot scheduler ceiling is 64 lines / 130 active slots.
- `afli_kernel80_irq_probe.prg` was completely stable, confirming the compact-kernel direction is viable, but it produced a large black rectangle in the upper half.
- `afli_kernel80_d018_only_probe.prg` passed with only a minor top marker line, so compact-kernel `$D018` switching is stable.
- `afli_kernel80_d011_only_probe.prg` reproduced the large black rectangle, so the issue is in the compact `$D011` path.
- `afli_kernel80_d011_const_probe.prg` passed, so repeated compact `$D011` writes are safe; the large rectangle is caused by changing y-scroll for FLI forcing.
- `afli_kernel80_d011_phase3_probe.prg` still produced the large black rectangle, so phase shifting alone is not enough.
- `afli_kernel32_d011_phase3_probe.prg` stayed stable but reduced the black rectangle into a shorter wide horizontal bar, matching the shorter 32-line forced-FLI window.
- `afli_kernel32_d011_early_probe.prg` stayed stable but removed the horizontal bars, which suggests it wrote the next `$D011` value before the current line's badline latch.
- `afli_kernel32_d011_latched_probe.prg` stayed stable but still had no horizontal bands and showed a medium black rectangle.
- `afli_d011_phase_sweep_probe.prg` stayed stable and reduced the black artifact to about three rows high, indicating phase-dependent behavior.
- `afli_d011_phase_blocks_probe.prg` stayed stable and showed five tiny black bars, but phase identity was still unclear.
- `afli_d011_phase_color_rows_probe.prg` stayed stable but still showed many one-row bars and side-edge shimmer, so fixed loop-counter phase is not identifying a clean answer.
- Gate 0A analyzer is now available at `src/tools/vice_screenshot_analyzer/analyze_vice_png.py`. It validated the calibrated `afli_kernel80_d011_only_probe.prg` VICE capture by detecting the large black rectangle and vertical bar structure with concrete pixel bounds.
- `afli_d011_d012sync_probe.prg` was captured and analyzed in VICE, then checked on real C64U hardware. Hardware matched the VICE capture closely enough to trust the analyzer workflow for the next AFLI diagnostics. The D012-sync probe was stable and did not show the same wide black rectangle as the calibrated D011-only failure, but it retained black vertical bar structure with colored AFLI-like bands/blocks.
- `afli_d011_d012sync_d018_probe.prg` was built as the one combined compact-kernel probe requested by Gate 2. It was captured in VICE at 20M cycles and diffed against the calibrated D011-only failure, the D012-sync candidate, and the D018-only control. Hardware matched the VICE window exactly by user report.
- `afli_8bank_stripe_probe.prg` was built from the same compact D012-derived `$D011` plus compact `$D018` kernel baseline, captured in VICE at 20M cycles, analyzed, diffed against the calibrated D011-only failure, the combined D012/D018 baseline, and the D018-only control, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_left_edge_probe.prg` was built from `afli_8bank_stripe_probe.c` with the same compact kernel and only synthetic content changed for left-edge markers. It was captured in VICE at 20M cycles, analyzed, diffed against `afli_8bank_stripe_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_sprite_overlay_probe.prg` was built from `afli_left_edge_probe.c` with the same compact kernel and left-edge marker content. It added two simple hardware sprites, captured in VICE at 20M cycles, analyzed, diffed against `afli_left_edge_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_gameplay_sprite_layout_probe.prg` was built from `afli_sprite_overlay_probe.c` with the same compact kernel and left-edge marker content. It replaced the two diagnostic sprites with six placeholder golfer sprites, one ball sprite, and one flag/cursor sprite, captured in VICE at 20M cycles, analyzed, diffed against `afli_sprite_overlay_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_sprite_phase_transition_probe.prg` was built from `afli_gameplay_sprite_layout_probe.c` with the same compact kernel, left-edge marker content, and eight-page sprite pointer setup. It changed only static sprite enable/layout states across representative gameplay phases, captured in VICE at 20M cycles, analyzed, diffed against `afli_gameplay_sprite_layout_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_sprite_animation_timing_probe.prg` was built from `afli_sprite_phase_transition_probe.c` with the same compact kernel, left-edge marker content, and eight-page sprite pointer setup. The final passing build keeps sprite data stable, uses a `$D011` raster-high-bit frame wait, and animates by changing sprite positions/colors. It was captured in VICE at 20M cycles, analyzed, diffed against `afli_sprite_phase_transition_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to move correctly on real C64U hardware.
- `afli_reu_bake_restore_probe.prg` was built from `afli_sprite_animation_timing_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, and sprite animation timing. It added only a tiny REU-backed bitmap bake/restore: one 8-byte bitmap cell is stashed to REU, overwritten locally, and fetched back on alternating frame bands. It was captured in VICE at 20M cycles with `-reu -reusize 16384`, analyzed, diffed against `afli_sprite_animation_timing_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to work on real C64U hardware.
- `afli_reu_color_byte_restore_probe.prg` was built from `afli_reu_bake_restore_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, and one-cell bitmap REU bake/restore. It added only one staged AFLI screen-page color-byte restore: one visible cell's eight screen-page bytes are copied to ordinary RAM at `$3000`, STASHed/FETCHed through REU as a contiguous 8-byte staging buffer, and CPU-copied back to the live screen pages. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, diffed against `afli_reu_bake_restore_probe_20m.png` and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_reu_color_row_restore_probe.prg` was built from `afli_reu_color_byte_restore_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, and one-cell bitmap REU bake/restore. It added only a staged four-cell AFLI screen-page color-byte restore: row 6, cols 28-31 from all eight screen pages are copied to ordinary RAM at `$3000`, STASHed/FETCHed through REU as a contiguous 32-byte staging buffer, and CPU-copied back to the live screen pages. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, diffed against `afli_reu_color_byte_restore_probe_20m.png`, `afli_reu_bake_restore_probe_20m.png`, and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_reu_color_8cell_row_restore_probe.prg` was built from `afli_reu_color_row_restore_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, and one-cell bitmap REU bake/restore. It added only a staged eight-cell AFLI screen-page color-byte restore: row 6, cols 28-35 from all eight screen pages are copied to ordinary RAM at `$3000`, STASHed/FETCHed through REU as a contiguous 64-byte staging buffer, and CPU-copied back to the live screen pages. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, diffed against `afli_reu_color_row_restore_probe_20m.png`, `afli_reu_color_byte_restore_probe_20m.png`, `afli_reu_bake_restore_probe_20m.png`, and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to work on real C64U hardware.
- `afli_reu_color_4x2_restore_probe.prg` was built from `afli_reu_color_8cell_row_restore_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, and one-cell bitmap REU bake/restore. It changed only the staged color-byte restore geometry from an 8x1 row to a 4x2 rectangle: row 6, cols 28-31 across two visible rows from all eight screen pages are copied to ordinary RAM at `$3000`, STASHed/FETCHed through REU as a contiguous 64-byte staging buffer, and CPU-copied back to the live screen pages. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, diffed against `afli_reu_color_8cell_row_restore_probe_20m.png`, `afli_reu_color_row_restore_probe_20m.png`, `afli_reu_color_byte_restore_probe_20m.png`, `afli_reu_bake_restore_probe_20m.png`, and the calibrated D011-only failure, deployed to USB after passing the VICE decision rule, and confirmed by the user to look identical on real C64U hardware.
- `afli_reu_4x2_bitmap_color_restore_probe.prg` was built from `afli_reu_color_4x2_restore_probe.c` with the same compact kernel, left-edge marker content, eight-page sprite pointer setup, representative phases, sprite animation timing, one-cell bitmap REU proof, and staged 4x2 color restore. It added only the matching bitmap bytes for the same 4x2 rectangle through ordinary RAM staging at `$3100`, kept color staging separate at `$3000`, and STASHed/FETCHed only ordinary-RAM staging buffers through REU. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, and diffed against the current 4x2 color baseline plus established controls. The user inspected visible VICE and reported it looked correct. Since all prior compact-kernel staged REU probes have matched hardware, same-pattern staged restore scaling is accepted from VICE unless the hardware interaction model changes.
- `afli_reu_4x2_bitmap_color_simple_probe.prg` was built from `afli_reu_4x2_bitmap_color_restore_probe.c` with the same compact kernel and the same staged 4x2 bitmap+color restore geometry. It removed the busy stress content and sprite animation, disabled sprites while preserving all eight screen-page sprite pointers, removed copied dead direct-live-bitmap REU bake code, and kept all REU STASH/FETCH calls on ordinary RAM staging buffers. It was captured in VICE at 20M cycles with `-reu -reusize 16384 -autostartprgmode 1`, analyzed, diffed against the requested controls, and repeat-captured. The analyzer reported 15 colors, no likely shifted bands, no calibrated wide black rectangle, and a `0.0%` repeat diff. Live VICE showed slight top flicker and a stable grey-column offset outside the restore target.
- Gate 0A analyzer batch was run in VICE and preserved under `build/vice_shots/gate0a_batch_20m/` with PNG screenshots plus JSON/text analyzer reports. The final comparison used 20M cycles because 10M captures made the three phase probes converge to identical early-looking screenshots.
- Analyzer result summary:
  - `afli_kernel80_d011_only_probe.prg` reproduced the calibrated failure: a `320x80` black horizontal bar at rows `43..122`, persistent vertical black bars, and `38.174%` black pixels.
  - `afli_kernel80_d011_const_probe.prg` removed the wide black rectangle; repeated compact `$D011=$3B` writes remain safe.
  - `afli_kernel80_d018_only_probe.prg` removed the wide black rectangle; compact `$D018` switching remains stable and mainly preserves vertical bar structure.
  - `afli_d011_phase_sweep_probe.prg`, `afli_d011_phase_blocks_probe.prg`, and `afli_d011_phase_color_rows_probe.prg` reduced the wide rectangle into smaller repeated bars, but did not identify a clean fixed loop-counter phase.
  - `afli_d011_d012sync_probe.prg` remained the best compact `$D011` candidate: no analyzer-detected wide black horizontal rectangle, useful colored AFLI-like blocks/bands, and persistent vertical bar structure.
  - `afli_d011_d012sync_d018_probe.prg` passed the combined-probe decision rule: no calibrated wide black rectangle, no collapse to monochrome, useful multicolor AFLI-like bands/blocks, and stable/local vertical structure.
  - `afli_8bank_stripe_probe.prg` passed the synthetic stripe VICE decision rule: 14-color palette, low black coverage (`2.3974%`), no likely shifted bands, no calibrated wide black rectangle, and differences from controls concentrated in the expected display area.
  - `afli_left_edge_probe.prg` passed the left-edge characterization decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `39.1774%` diff versus the 8-bank stripe baseline bounded to display content area, and hardware matched VICE.
  - `afli_sprite_overlay_probe.prg` passed the hardware-sprite overlay decision rule: 15-color palette, no likely shifted bands, no calibrated wide black rectangle, `4.8981%` diff versus the left-edge baseline bounded to `[104, 75, 263, 210]`, and hardware matched VICE.
  - `afli_gameplay_sprite_layout_probe.prg` passed the static gameplay-layout sprite decision rule: 15-color palette, no likely shifted bands, no calibrated wide black rectangle, `6.9259%` diff versus the sprite-overlay baseline bounded to `[99, 75, 291, 210]`, and hardware matched VICE.
  - `afli_sprite_phase_transition_probe.prg` passed the static sprite phase-transition decision rule: 15-color palette, no likely shifted bands, no calibrated wide black rectangle, `2.4921%` diff versus the gameplay-layout baseline bounded to `[99, 45, 218, 174]`, and hardware matched VICE.
  - `afli_sprite_animation_timing_probe.prg` passed the simple animation timing decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `2.5343%` diff versus the phase-transition baseline bounded to `[95, 83, 291, 174]`, and hardware movement matched VICE.
  - `afli_reu_bake_restore_probe.prg` passed the tiny REU-backed bitmap bake/restore decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `0.9622%` diff versus the animation baseline bounded to `[95, 45, 167, 173]`, and hardware matched VICE.
  - `afli_reu_color_byte_restore_probe.prg` passed the staged one-cell AFLI screen-page color-byte restore decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `0.7008%` diff versus the REU bitmap baseline bounded to `[91, 45, 167, 173]`, and hardware matched VICE.
  - `afli_reu_color_row_restore_probe.prg` passed the staged four-cell AFLI screen-page color-byte restore decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `1.2714%` diff versus the one-cell staged baseline bounded to `[91, 45, 167, 173]`, `0.9928%` diff versus the REU bitmap baseline bounded to `[95, 45, 159, 173]`, and hardware matched VICE.
  - `afli_reu_color_8cell_row_restore_probe.prg` passed the staged eight-cell AFLI screen-page/color-byte restore decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `0.0613%` diff versus the four-cell staged baseline bounded to `[128, 45, 159, 50]`, `1.2102%` diff versus the one-cell staged baseline bounded to `[91, 45, 167, 173]`, `0.9316%` diff versus the REU bitmap baseline bounded to `[95, 105, 148, 173]`, and hardware matched VICE.
  - `afli_reu_color_4x2_restore_probe.prg` passed the staged 4x2 AFLI screen-page/color-byte restore decision rule: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `0.0%` diff versus the eight-cell staged baseline, `0.0613%` diff versus the four-cell staged baseline bounded to `[128, 45, 159, 50]`, `1.2102%` diff versus the one-cell staged baseline bounded to `[91, 45, 167, 173]`, `0.9316%` diff versus the REU bitmap baseline bounded to `[95, 105, 148, 173]`, and hardware matched VICE.
- `afli_reu_4x2_bitmap_color_restore_probe.prg` passed the combined 4x2 bitmap plus staged AFLI screen-page/color-byte restore decision rule in VICE: 14-color palette, no likely shifted bands, no calibrated wide black rectangle, `0.1149%` diff versus the 4x2 color baseline bounded to `[56, 84, 71, 99]`, `0.1762%` diff versus the four-cell staged baseline bounded to `[56, 45, 159, 99]`, `1.3251%` diff versus the one-cell staged baseline bounded to `[56, 45, 167, 173]`, `1.0465%` diff versus the REU bitmap baseline bounded to `[56, 84, 148, 173]`, and visible VICE looked correct to the user.
- `afli_reu_4x2_bitmap_color_simple_probe.prg` passed the simplified combined restore decision rule in VICE: 15-color palette, no likely shifted bands, no calibrated wide black rectangle, ordinary-RAM-only staging at `$3000/$3100`, and `0.0%` diff between two independent 20M captures. Diffs versus older busy baselines are broad by design (`~43%`) because the visual presentation was simplified. The live VICE run is usable by eye, but the remaining tall grey guide columns are still distracting.
- `afli_reu_4x2_bitmap_color_cleanup_probe.prg` passed stability checks but failed the visual cleanup goal: 6-color palette, no likely shifted bands, no calibrated wide black rectangle, and `0.0%` repeat diff, but persistent light-grey vertical regions remained around `x=32..55` and `x=104..119`.
- Recommendation: stop producing more fixed phase-sweep variants. Continue compact-kernel work from the simplified 4x2 staged restore model, but do an AFLI-column/edge isolation diagnostic before scaling restore regions. Hardware retest is needed when changing REU access shape, crossing into materially larger/page- or bank-boundary transfers, changing the compact AFLI kernel, adding turbo/display interaction, adding sprite multiplexing, attempting full-region restore, or integrating bitmap stamps/trees. Do not STASH directly from live AFLI screen pages.

### Gate 0A: VICE Screenshot Analyzer

**Purpose:** turn VICE captures into deterministic visual evidence before each new AFLI hardware test.

**Status:** IMPLEMENTED / BATCH COMPLETE

**Tests:**
- Use `src/tools/vice_screenshot_analyzer/analyze_vice_png.py` to read VICE PNG screenshots.
- Scan pixels in strict top-left to bottom-right order and store exact RGB values as reconstructable per-row color runs.
- Report image size, exact palette, per-row color runs, large solid-region bounding boxes, horizontal bars, vertical bars, and likely shifted bands.
- Support screenshot-to-screenshot comparison, especially against a known calibrated hardware-matching capture.
- Use the calibrated `afli_kernel80_d011_only_probe.prg` VICE capture as the failure baseline fixture.
- Use `afli_d011_d012sync_probe.prg` as the first current diagnostic confirmed to match real C64U hardware.
- Preserve the compact AFLI/raster batch in `build/vice_shots/gate0a_batch_20m/` as the current visual ledger.
- Use `afli_d011_d012sync_d018_probe.prg` as the current combined compact-kernel baseline for AFLI display diagnostics.
- Use `afli_reu_4x2_bitmap_color_simple_probe.prg` as the current simplified compact AFLI + staged REU restore functional baseline. Keep `afli_reu_4x2_bitmap_color_cleanup_probe.prg` as the stable-but-visually-incomplete cleanup evidence, `afli_reu_4x2_bitmap_color_restore_probe.prg` as the previous busy combined 4x2 control, `afli_reu_color_4x2_restore_probe.prg` as the staged 4x2 color-only control, `afli_reu_color_8cell_row_restore_probe.prg` as the eight-cell staged color-row restore control, `afli_reu_color_row_restore_probe.prg` as the four-cell staged color-row restore control, `afli_reu_color_byte_restore_probe.prg` as the one-cell staged color-byte restore control, `afli_reu_bake_restore_probe.prg` as the bitmap-only REU restore control, `afli_sprite_animation_timing_probe.prg` as the no-REU animation control, `afli_sprite_phase_transition_probe.prg` as the prior static phase-transition control, `afli_gameplay_sprite_layout_probe.prg` as the prior static all-sprite layout control, `afli_sprite_overlay_probe.prg` as the prior two-sprite control, `afli_left_edge_probe.prg` as the current no-sprite compact AFLI content baseline, and `afli_8bank_stripe_probe.prg` as the previous 8-screen-bank stripe baseline.

**Pass criteria:**
- The analyzer reports the known calibrated capture's large black rectangle and vertical black/white bar regions with concrete pixel bounds. COMPLETE.
- The same tool can summarize AFLI diagnostic captures without relying on manual visual interpretation. COMPLETE for the Gate 0A compact AFLI/raster batch.
- Hardware reports only need to confirm whether the C64U screen matches the VICE capture when a probe changes a significant hardware interaction factor. CONFIRMED for `afli_d011_d012sync_probe.prg`, `afli_d011_d012sync_d018_probe.prg`, `afli_8bank_stripe_probe.prg`, `afli_left_edge_probe.prg`, `afli_sprite_overlay_probe.prg`, `afli_gameplay_sprite_layout_probe.prg`, `afli_sprite_phase_transition_probe.prg`, `afli_sprite_animation_timing_probe.prg`, `afli_reu_bake_restore_probe.prg`, `afli_reu_color_byte_restore_probe.prg`, `afli_reu_color_row_restore_probe.prg`, `afli_reu_color_8cell_row_restore_probe.prg`, and `afli_reu_color_4x2_restore_probe.prg`. `afli_reu_4x2_bitmap_color_restore_probe.prg` and `afli_reu_4x2_bitmap_color_simple_probe.prg` are VICE-accepted because they preserve the same compact kernel and staged REU interaction model.

### Gate 1: Port Known-Good REU Helper

**Purpose:** make the golf repo use the same direct REU pattern already proven in `c64uos-simplified`.

**VICE setup:** REU tests in VICE must launch x64sc with `-reu -reusize 16384` so the emulator exposes a 16 MiB REU matching the C64U target. VICE REU results are not yet trusted as hardware-predictive until a matching REU probe is checked on real C64U hardware.

**Tests:**
- Add a minimal `src/c64/game/reu_probe.c` or equivalent.
- Port the direct `$DF00-$DF0A` transfer routine.
- Test STASH/FETCH round trips at REU banks 0, 1, 15, and 255.
- Test transfer sizes of 256 bytes, 1KB, 9KB, 16KB, and a ReadyOS-style large window of `$B600` bytes.
- Record timing for each size.

**Pass criteria:**
- Checksums match after every round trip.
- High REU banks address correctly.
- 9KB and 16KB transfers are fast enough for screen/background restore use.
- The `$B600` large-window test succeeds, giving confidence that full-frame or multi-buffer restores are realistic.

### Gate 1B: Host Memory-Map Contract

**Purpose:** prevent silent overlap between code, AFLI buffers, sprite data, staging RAM, and resident REU helpers.

**Tests:**
- Define the intended C64 RAM windows in a JSON or simple Python spec.
- Verify build outputs do not overlap protected ranges.
- Verify the REU bank layout table is internally consistent.
- Add explicit checks for AFLI bitmap, 8 screen banks, color/staging buffers, sprite data, and any resident helper code.

**Pass criteria:**
- A host-side script fails the build when any generated PRG or map file violates the memory contract.
- The script is cheap enough to run as part of normal validation.

### Gate 2: Gameplay Display Direction

**Status:** PIVOTING FROM AFLI GAMEPLAY TO STANDARD-HIRES/MULTICOLOR SPLIT-SCREEN EXPLORATION

**Purpose:** prove a practical gameplay display path before integrating rendering.

Current direction: pause AFLI gameplay scaling. AFLI remains possible for static/beauty screens, but gameplay exploration now prioritizes standard-hires ground rendering with a later optional multicolor sky/horizon split. This avoids the compact AFLI grey-column artifacts while preserving the C64U advantages: REU-backed content, turbo-assisted redraws, and sprites for moving gameplay objects.

**Current non-AFLI test:**
- `polygon_budget_turbo_probe.prg` measures standard-hires Oscar64 polygon-fill redraw time for 10, 25, 50, and 100 terrain-like quads at normal speed and with `$D031=15`.
- It uses CIA timers, not raster IRQ timing, and prints elapsed frame estimates after the benchmark. Existing frame estimates used a PAL divisor, so treat them as historical labels rather than a PAL design requirement. The next timing probe should show raw ticks, elapsed time, and PAL/NTSC frame estimates separately.
- VICE smoke-tested successfully and produced a readable table. In VICE, normal and turbo columns match because x64sc does not emulate the C64U `$D031` turbo speedup.
- Hardware result: PASS. With `Turbo Control: U64 Turbo Registers`, the displayed 10/25/50/100 polygon frame estimates were `13/25/45/85` at 1MHz and `0/0/1/1` with `$D031=15` turbo.
- `standard_hires_course_model_probe.prg` hardware result: PASS. User reported the richer standard-hires-only course model worked on real C64U hardware.
- `multi_hole_standard_hires_probe.prg` build result: COMPLETE. The probe stays in standard hires only and uses four key-cycled variants: dogleg left, dogleg right with water carry, bunker-heavy approach, and shifted green/approach target. It uses the same `$4000` screen / `$6000` bitmap layout and a `$D031=15` turbo-wrapped render pass as the prior standard-hires course model work.
- `multi_hole_standard_hires_probe.prg` hardware result: PASS. User reported all four key-cycled standard-hires hole variants worked on real C64U hardware. The upper-left signature-like line and small vertical rectangle were confirmed as the intentional variant marker drawn into the bitmap, not a display artifact.
- `standard_hires_detail_timing_probe.prg` hardware result: PASS. For 50/75/100 polygons, real C64U hardware displayed `66/98/130` frames at 1MHz and `1/2/2` frames with `$D031=15` turbo. The first `getch()` and `getchx()` builds did not accept keypresses after the table, but the raw keyboard-matrix polling rebuild worked: pressing a key after the results screen entered visual mode, and subsequent keypresses cycled the three visual detail levels.
- Input lesson: after a probe borrows CIA timers for measurement, prefer direct keyboard-matrix polling for any post-benchmark hardware input instead of relying on conio/KERNAL keyboard state.
- `standard_hires_perspective_refinement_probe.prg` initial hardware result: PASS / CAMERA TUNING UPDATED. User reported the perspective refinement appeared to work, then requested a slight Leaderboard-like camera adjustment: lower the horizon to reserve more sky/horizon-zone height for the planned screen-zone strategy. Rebuilt the probe with lower-horizon perspective tunings.
- `standard_hires_golfer_scale_probe.prg` build/deploy result: COMPLETE. This starts from the lower-horizon perspective scene and adds a simple three-hardware-sprite golfer placeholder at foreground scale. It is a scale/composition check only: no REU, AFLI, split-screen, tree stamps, animation, or sprite phase logic. The PRG was copied to the USB drive for hardware testing.
- Host course-model preview result: COMPLETE. `src/tools/course_model_editor/` now contains a standalone browser preview/generator. It uses compact hole JSON in yards (`x` lateral, `z` down-hole distance, `elev` height), four hardcoded examples, constrained random sample-hole generation, editable centerline elevation stations, flat/uphill/valley/rolling elevation presets, top-down and C64-style perspective views, generated fairway/green/water/bunker/rough/base polygons, terrain counts, 50/75/100 polygon budget targets plus high-detail 200/300 redraw-probe targets, and debug JSON plus C/Oscar64-friendly array export. It uses a constrained golf-specific model, not Blender, and deliberately does not add REU, split-screen, AFLI, tree stamps, or golfer animation.
- Generated-hole probe hardware result: PASS. `src/c64/game/generated_hole_standard_hires_probe.c` renders one high-detail dogleg-left course-model draw list from `src/tools/course_model_editor/` as standard-hires-only course polygons. It uses the existing `$4000` screen / `$6000` bitmap layout, the existing turbo-wrapped Oscar64 bitmap polygon fill path, a `100 / 200 / 300` detail ladder, raw CIA-timer measurements, NTSC elapsed milliseconds/seconds, separate PAL/NTSC frame estimates, and raw keyboard-matrix polling after timing. Build output: `build/generated_hole_standard_hires_probe.prg`. User reported that it worked on real C64U hardware; detailed timing values are still pending. Preserve the validated hardware budget facts: standard-hires polygon rendering is practical on C64U, 50-100 polygons are already safe, detail timing measured `66/98/130` frames at 1MHz and `1/2/2` frames with `$D031=15` turbo for 50/75/100 polygons, and `conio`/`getch` is not trusted after CIA-timer benchmarks.
- Immediate next action: record the normal `N` timing rows and turbo `T` timing rows for 100/200/300 polygons from `generated_hole_standard_hires_probe.prg`, then use those results to choose the next course-model budget target.
- Do not implement more generator changes before the timing rows are captured. Decision rule: if 300 polygons is comfortably quick under turbo, target richer once-per-shot redraws around 300 polygons; if 200 is good but 300 is too slow, split budgets into about 100 polygons for fast preview/interaction and about 200 polygons for final redraw; if only 100 is comfortable, keep generation near the validated 50-100 range and improve polygon quality rather than count. After the budget decision, tune high-detail output around meaningful course features: green/apron shape, hazard contours, dogleg-side rough, and per-hole camera presets.

Generated-hole probe pass criteria:
- The exported hole renders recognizably in standard hires with fairway, green, water, bunker, rough/base, and elevation-influenced projection.
- The timing table reports raw ticks and elapsed time, not only PAL-derived frame counts.
- NTSC and PAL frame estimates are shown separately.
- Keypresses cycle detail/visual modes using raw keyboard-matrix polling.
- No AFLI, REU, split-screen, tree stamps, or golfer animation are introduced.
- The result is sufficient to choose between a `50-100` polygon budget, a richer `200-300` once-per-shot redraw budget, or separate fast-preview/rich-redraw budgets.

Post-pass planning criteria:
- Record the raw timing rows before changing code again.
- Use timing results to pick one of three generator budget paths: 300-rich, 100/200 split, or 50-100 conservative.
- Only after that decision, improve generator quality with meaningful high-detail polygons rather than filler density.

**Tests:**
- Debug or replace the current AFLI raster routine after both `afli_probe.prg` and `afli_probe_asm.prg` produced fast flashing plus a thick scrolling horizontal band.
- Combined compact-kernel probe `afli_d011_d012sync_d018_probe.prg` is built, captured, analyzed, diffed, deployed, and hardware-confirmed.
- Continue compact-kernel tuning from `afli_d011_d012sync_d018_probe.prg` because it avoids the calibrated `320x80` black rectangle, preserves useful multicolor AFLI-like bands, and keeps artifacts stable/local enough for the next diagnostic step.
- If a later compact `$D011+$D018` step reintroduces the wide rectangle, collapses to mostly monochrome output, or grows artifacts into repeated full-width bars, stop hand-tuning compact loops and port a known-good PAL FLI/AFLI display kernel.
- Synthetic AFLI stripe pattern `afli_8bank_stripe_probe.prg` uses 8 screen RAM banks on top of the confirmed compact-kernel baseline, shows deliberately different colors per 8x1 strip, passed the VICE/analyzer decision rule, and matched real C64U hardware.
- Left-edge probe `afli_left_edge_probe.prg` uses the same compact D012-derived `$D011` plus `$D018` kernel with clear vertical reference markers in the leftmost 0-40 pixels and known-safe comparison markers farther right. It passed the 20M-cycle VICE/analyzer/diff workflow and matched real C64U hardware.
- Hardware-sprite overlay probe `afli_sprite_overlay_probe.prg` uses the same compact kernel and left-edge marker content with two simple hardware sprites over the AFLI screen. It passed the 20M-cycle VICE/analyzer/diff workflow, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the sprite diff local/stable, and matched real C64U hardware.
- Static gameplay-layout sprite probe `afli_gameplay_sprite_layout_probe.prg` uses the same compact kernel and left-edge marker content with six golfer placeholders, one ball sprite, and one flag/cursor sprite. It passed the 20M-cycle VICE/analyzer/diff workflow, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the sprite diff local/stable, and matched real C64U hardware.
- Static sprite phase-transition probe `afli_sprite_phase_transition_probe.prg` uses the same compact kernel, left-edge marker content, and eight-page sprite pointer setup while changing only static sprite enable/layout states between representative phases. It passed the 20M-cycle VICE/analyzer/diff workflow, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the sprite diff local/stable, and matched real C64U hardware.
- Simple sprite animation timing probe `afli_sprite_animation_timing_probe.prg` uses the same compact kernel, left-edge marker content, and eight-page sprite pointer setup while animating via stable sprite position/color updates. It passed the 20M-cycle VICE/analyzer/diff workflow, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the sprite diff local/stable, and matched real C64U hardware.
- Tiny REU bitmap bake/restore probe `afli_reu_bake_restore_probe.prg` uses the same compact kernel and sprite-animation baseline while stashing/fetching one 8-byte bitmap cell through a 16MB REU. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and matched real C64U hardware.
- Staged AFLI color-byte restore probe `afli_reu_color_byte_restore_probe.prg` uses the same compact kernel and REU bitmap baseline while stashing/fetching one visible cell's eight AFLI screen-page color bytes through a staging buffer at `$3000`. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and matched real C64U hardware.
- Four-cell staged AFLI color-row restore probe `afli_reu_color_row_restore_probe.prg` uses the same compact kernel and REU bitmap/color-byte baseline while stashing/fetching row 6, cols 28-31 from all eight AFLI screen pages through a 32-byte staging buffer at `$3000`. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and matched real C64U hardware.
- Eight-cell staged AFLI color-row restore probe `afli_reu_color_8cell_row_restore_probe.prg` uses the same compact kernel and REU bitmap/color-byte baseline while stashing/fetching row 6, cols 28-35 from all eight AFLI screen pages through a 64-byte staging buffer at `$3000`. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and matched real C64U hardware.
- 4x2 staged AFLI color-rectangle restore probe `afli_reu_color_4x2_restore_probe.prg` uses the same compact kernel and REU bitmap/color-byte baseline while stashing/fetching row 6, cols 28-31 across two visible rows from all eight AFLI screen pages through a 64-byte staging buffer at `$3000`. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and matched real C64U hardware.
- Combined 4x2 bitmap plus staged AFLI color-rectangle restore probe `afli_reu_4x2_bitmap_color_restore_probe.prg` uses the same compact kernel and 4x2 color baseline while adding matching 4x2 bitmap bytes through a separate 64-byte staging buffer at `$3100`. It passed the 20M-cycle VICE/analyzer/diff workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, kept the diff local/stable, and looked correct in visible VICE.
- Simplified combined 4x2 bitmap plus staged AFLI color-rectangle restore probe `afli_reu_4x2_bitmap_color_simple_probe.prg` uses the same compact kernel and same staged 4x2 model while removing the busy left-edge stress scene and sprite motion. It passed the 20M-cycle VICE/analyzer/repeat-capture workflow with `-reu -reusize 16384 -autostartprgmode 1`, avoided the wide black rectangle, preserved multicolor AFLI-like strip color, and produced a `0.0%` repeat diff. Live VICE revealed slight top flicker and a stable offset in a grey guide column; both are outside the restore target but make the diagnostic less clean by eye.
- Grey-column cleanup probe `afli_reu_4x2_bitmap_color_cleanup_probe.prg` uses the same staged 4x2 restore model and ordinary-RAM-only REU transfers, with sprites disabled and blank valid sprite pointers. It passed the VICE stability checks with a 6-color palette, no likely shifted bands, no calibrated wide black rectangle, and a `0.0%` repeat diff. It did not pass the visual cleanup criterion because light-grey vertical regions remained.

**Next planned probe:** AFLI-column/edge isolation for the remaining grey regions

- Start from the simplified 4x2 staged restore model or the cleanup probe, whichever is clearer.
- Keep the exact compact D012-derived `$D011` plus `$D018` kernel.
- Keep the same staged 4x2 bitmap+color restore size; do not scale yet.
- Isolate whether the remaining light-grey columns are compact AFLI/FLI edge exposure, screen-page tail/pointer exposure, bitmap-tail data, or another page-boundary artifact.
- Leave only the temporary-marker sample plus restored 4x2 target once the column source is understood.
- Keep bitmap and screen-page/color staging separate and below `$4000`.
- STASH/FETCH only ordinary-RAM staging buffers through REU, never live AFLI screen pages or live bitmap memory.
- Build with Oscar64 using `-dNUM_IRQS=4`.
- Run VICE with `-reu -reusize 16384 -autostartprgmode 1`, capture at 20M cycles, analyze with `src/tools/vice_screenshot_analyzer/analyze_vice_png.py`, and repeat-capture to confirm stability.
- Pass criteria: no calibrated wide black rectangle, no likely shifted bands, preserved multicolor AFLI-like strip color, `0.0%` repeat diff, and a cleaner human-readable target before scaling. Hardware retest is optional unless the probe changes the REU access shape, AFLI kernel, sprite timing model, turbo/display interaction, or scale enough to cross a materially new transfer boundary.

**Pass criteria:**
- AFLI color changes appear stable on hardware.
- The FLI bug is either hidden or predictable.
- Sprites remain usable over the AFLI display.

### Gate 3: AFLI Polygon Write Proof

**Purpose:** prove that real-time geometry can write into AFLI memory correctly.

**Tests:**
- Render one filled triangle into AFLI.
- Render overlapping polygons with painter's algorithm order.
- Add two terrain fill patterns.
- Compare render timing against the standard hires polygon proof.

**Pass criteria:**
- Filled polygons appear in the expected colors.
- No unintended screen-bank color corruption.
- Timing remains acceptable for a once-per-shot render.

### Gate 4: REU Sky Slice Proof

**Purpose:** prove the panorama fetch idea with the real display memory layout.

**Tests:**
- Store a fake wide sky panorama in REU.
- Fetch only the top 80 rows into the AFLI screen.
- Scroll by column offset with wraparound.
- Measure fetch time per update.

**Pass criteria:**
- Sky scrolls without visible tearing or bad wrapping.
- Fetch time supports interactive aiming, or the UI can step the sky at an acceptable rate.

### Gate 5: Bitmap Stamp Proof

**Purpose:** prove the tree/vegetation approach.

**Tests:**
- Composite masked stamps in 5 distance bands.
- Test 5, 15, and 30 stamps in one scene.
- Sort stamps back-to-front.
- Fetch stamp data from REU rather than embedding all stamps in C64 RAM.

**Pass criteria:**
- Transparent pixels preserve the background.
- Stamps look acceptable in AFLI.
- 15 to 30 stamps render within the chosen redraw budget.

### Gate 6: Integrated Scene Proof

**Purpose:** prove the complete visual architecture on one screen.

**Tests:**
- Display AFLI sky from REU.
- Render AFLI ground polygons with fill patterns.
- Composite bitmap-stamped trees.
- Overlay golfer, ball, flag, and cursor sprites.
- Switch turbo on for rendering and off for display/I/O-sensitive sections.

**Pass criteria:**
- All layers are visible and stable together.
- No memory collisions between AFLI banks, sprites, code, and working buffers.
- Full redraw is fast enough to feel responsive after a shot.

### Gate 7: Gameplay Slice

**Purpose:** prove the render architecture supports the intended game loop.

**Tests:**
- Aiming phase with sky rotation.
- Swing phase with placeholder golfer sprites.
- Ball flight as one sprite over a frozen bitmap.
- Landing phase redraw from the new ball position.
- Background restore for baked/static elements using REU.

**Pass criteria:**
- The phase transitions are visually clean.
- The ball flight feels responsive.
- The redraw-after-landing loop works repeatedly without corruption.

## Decision Points

- If Gate 2 fails, AFLI is the wrong v1 gameplay mode. Fall back to standard hires or multicolor bitmap for gameplay and keep AFLI for static screens.
- If Gate 3 fails, the AFLI wrapper must be simplified or the renderer should target a less demanding display mode.
- If Gate 4 is too slow for smooth aiming, sky scrolling can become stepped rather than continuous.
- If Gate 5 is too slow, reduce stamp count, pre-bake more vegetation into tee-shot/background images, or lower stamp detail.
- If Gate 6 fails because of turbo/display interaction, constrain turbo use to hidden redraw phases and keep visible interaction at 1MHz.
- If a raster-timed feature passes on PAL but fails on NTSC, it cannot be required for v1 gameplay unless we explicitly decide to make PAL display mode a user requirement. The current default is not to require that.

## Hardware Test Log Template

| Date | PRG | Hardware/Firmware | REU Size | Result | Timing | Notes |
|---|---|---|---|---|---|---|
| YYYY-MM-DD | `example.prg` | Ultimate 64 / firmware version | 16MB | PASS/FAIL | cycles or ms | Visual notes, corruption, input behavior |
