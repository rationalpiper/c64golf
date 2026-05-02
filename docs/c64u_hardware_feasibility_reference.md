# C64U Hardware Feasibility Reference

**Created:** April 30, 2026  
**Purpose:** running reference for real C64 Ultimate hardware findings during C64 Golf feasibility testing.

This document captures what was actually observed on hardware. Treat it as project memory: when a test passes, fails, or teaches a hardware-specific lesson, record it here before changing the architecture.

Expected-screen SVG mockups are retired for low-level raster/AFLI diagnostics because they did not match observed hardware behavior. Use VICE screenshots, hardware observations, and concrete stability/artifact notes as the visual baseline instead.

VICE has been calibrated against real hardware for `afli_kernel80_d011_only_probe.prg`: both showed the same stable blue-border/vertical-bar pattern with the large black rectangle in the upper half. The Gate 0A host-side PNG analyzer is now implemented at `src/tools/vice_screenshot_analyzer/analyze_vice_png.py`; it scans exact RGB pixels, reports palette/runs/regions/bars/shift candidates, and produces screenshot diffs. `afli_d011_d012sync_probe.prg` was captured and analyzed in VICE, then checked on real C64U hardware; the hardware image matched the VICE capture and the written analyzer-based description was confirmed accurate. `afli_d011_d012sync_d018_probe.prg`, the combined D012-derived `$D011` plus compact `$D018` probe, also matched VICE on real C64U hardware. Next AFLI diagnostics should use analyzer reports as the visual ledger before new hardware runs.

## Current Hardware Test Results

| Test PRG | Result | Observation | Interpretation |
|---|---|---|---|
| `hello_test.prg` | PASS | Displayed prompt, accepted keypress, returned to BASIC `READY.` in cyan. | Oscar64-built PRG runs, text output works, keyboard input works, clean exit works. Cyan `READY.` is expected because the program last set text color to cyan. |
| `reu_test.prg` | PASS | User reported REU test passed. | Baseline REU detect/stash/fetch path works on target hardware. This supports the REU-heavy architecture. |
| `polygon_test.prg` original | FAIL | Crashed/dropped to `READY.`. | Original bitmap at `$2000` overlapped live Oscar64 program memory. The map showed linked code/data/BSS extending past `$2000`. |
| `polygon_test.prg` after buffer move | PARTIAL/FAIL | No BASIC crash; showed only a rectangle and froze. | Memory collision was fixed, bitmap mode is alive, but the 3D projection/render proof is not valid yet. Need a simpler 3D point/line probe before trusting `vector3d` usage. |
| `bitmap_probe.prg` | PASS | Drew several shapes quickly, then stayed on screen with no input response. | Expected behavior: the probe intentionally loops forever. Oscar64 hires bitmap mode and fixed 2D polygon fills work on hardware using VIC bank 1. |
| `turbo_test.prg` original | FAIL | Ran but showed almost identical 1MHz/turbo timings. | The combined test did not isolate turbo correctly. It also originally shared the `$2000` bitmap-overlap bug. |
| `turbo_probe.prg` before U64 menu change | FAIL | Same speed at normal/turbo. | Software turbo was not enabled in the C64U menu. `$D031` writes are ignored unless the menu exposes turbo registers. |
| `turbo_probe.prg` after U64 menu change | PASS | User reported turbo was about `14x`, then `13x` on a repeat run. | `$D031` software turbo works when the C64U menu is set correctly. Measured speedup is less than theoretical 48x, but enough to validate turbo-assisted redraw as real. Use `13x-14x` as the current observed range. |
| `projection_probe.prg` | PASS | Drew a 3D line drawing. User observed two white bars above/below the box were asymmetric, extending farther left than right. | Basic Oscar64 `mat4_make_perspective()` plus `vec3_project()` works on hardware. The asymmetry should be tracked, but it does not block moving to a simple filled projected polygon probe. |
| `filled_projection_probe.prg` | PASS | Drew three white rectangles longer horizontally than vertically; two thinner bars near top/bottom and a larger filled middle rectangle. User later noted the larger middle rectangle was somewhat to the right of the other two. | Projected coordinates can feed `bm_polygon_fill()` successfully on hardware. The rectangular appearance is expected because this probe used quads parallel to the camera plane rather than golf-ground trapezoids. Track the rightward offset with the earlier projection asymmetry before trusting final camera/framing math. |
| `terrain_probe.prg` | PARTIAL PASS | User reported the hardware output was close to the intended terrain layout. | Terrain-shaped projected fills are broadly working, but visual calibration/framing still needs more precise comparison before declaring this layer clean. |
| `terrain_landmark_probe.prg` first build | PARTIAL/FAIL | Landmark crosses appeared, but letters did not. User saw a plus and a one-cell solid white rectangle where each letter should be. Also saw a long one-row white bar at the top, extending farther left than right. | Projected landmark positions rendered, but `bm_put_string()` text was not reliable enough for calibration. Rebuilt the same PRG with no text rendering at all: vector-drawn letters only, no title/footer strings. |
| `terrain_landmark_probe.prg` vector-label build | PASS | User saw all six labels: `L`, `G`, `R`, `W`, `F`, and `B`. | Vector-drawn labels work on hardware. Avoid `bm_put_string()` for visual calibration probes unless text rendering itself is under test. |
| `terrain_landmark_probe.prg` calibration check | PASS | User confirmed the labels were in the expected regions and the guide lines were usable. | View-space terrain projection is calibrated well enough to proceed to painter sorting with terrain-like overlapping shapes. |
| `painter_sort_probe.prg` first build | PARTIAL | User saw `+B` on the right and likely `+W` on the left; did not see `F`; the expected visual reference also made `G` hard/missing. Fairway shape seemed correctly rendered. | Painter-sorted terrain geometry is promising, but white labels over white fairway/green were not visible enough. Rebuilt with black backing boxes behind every vector label. |
| `painter_sort_probe.prg` green/black build | PASS | User reported it worked and saw `G` plus `WFB`. | Painter-sorted terrain geometry and vector labels are visible on hardware. Track the `WFB` clustering/spacing before using this as final calibration, but the painter-sort layer is feasible. |
| `camera_view_probe.prg` | PASS | User reported it worked. | Manual camera/view matrix setup works on hardware when layered onto green/black painter-sorted diagnostic terrain. This clears the main standard-hires 3D terrain pipeline risk before AFLI. |
| `polygon_budget_turbo_probe.prg` | PASS | Hardware table: 10/25/50/100 polygons measured `13/25/45/85` frames at 1MHz and `0/0/1/1` frames with `$D031=15` turbo. | Standard-hires Oscar64 polygon fill has enough C64U turbo headroom for a much richer gameplay ground model. Use 50-100 polygons as practical near-term probe territory, while remembering that the displayed turbo values are rounded frame estimates. |
| `standard_hires_course_model_probe.prg` | PASS | User reported the richer standard-hires course model worked on real C64U hardware. | The standard-hires-only gameplay ground direction is viable enough to continue. Next useful probe should stay in standard hires and test 3-4 course-model variants before introducing timing/detail controls, split-screen, REU, sprites, AFLI, or tree stamps. |
| `multi_hole_standard_hires_probe.prg` | PASS | User reported the probe worked on real C64U hardware. All four key-cycled standard-hires hole variants displayed correctly. The upper-left signature/cursor-like marker was intentional variant-ID bitmap content, not a display glitch. | Standard-hires multi-hole course-model variety and keyboard cycling are validated enough to continue with the detail/timing probe. |
| `standard_hires_detail_timing_probe.prg` | PASS | Hardware table for 50/75/100 polygons: `66/98/130` frames at 1MHz and `1/2/2` frames with `$D031=15` turbo. The first `getch()` and `getchx()` builds did not respond to keypresses after the timing table, but the raw C64 keyboard-matrix polling rebuild worked: after the results screen, pressing a key entered visual mode and subsequent keypresses cycled the scenes. | The heavier synthetic detail scenes remain fast enough under C64U turbo. Direct keyboard-matrix polling is the safer input path after probes borrow CIA timers. With multi-hole and detail/timing probes passed, the next useful standard-hires step can explore a multicolor-sky/standard-hires-ground split, or one more standard-hires-only course refinement if desired. |
| `standard_hires_perspective_refinement_probe.prg` | PASS / CAMERA TUNING UPDATED | User reported the perspective refinement appeared to work. Follow-up direction: keep the Leaderboard-like camera but lower the horizon slightly to give the sky/horizon zone more vertical room for the planned screen-zone strategy. Rebuilt the probe with lower-horizon perspective tunings. | Retest the updated build and choose which of the three lower-horizon tunings best balances sky space, horizon readability, and course foreshortening. |
| `standard_hires_golfer_scale_probe.prg` | BUILT / DEPLOYED / NEEDS HARDWARE | Built and copied to USB as a standard-hires perspective scene with a simple three-hardware-sprite golfer placeholder over the lower-horizon camera tunings. First user check could not see the golfer. Rebuilt as a thicker all-white three-sprite silhouette, moved closer to center-left, and now reasserts sprite pointers/colors/enable after each turbo render pass. It is meant only to judge golfer footprint versus perspective/camera scale; it does not add REU, AFLI, split-screen, tree stamps, animation, or sprite phase logic. | Hardware should confirm that the all-white three-sprite golfer appears over the course, that keypresses still cycle the three perspective tunings, and whether the golfer footprint feels appropriate for the planned camera baseline. |
| `src/tools/course_model_editor/` | HOST TOOL BUILT | Standalone browser preview/generator for the 2.5D course-model pipeline. It loads four compact yard-based hole examples, appends constrained random sample holes, edits centerline elevation stations, provides flat/uphill/valley/rolling elevation presets, previews top-down and C64-style standard-hires perspective views, generates base/rough/fairway/green/water/bunker polygons, reports terrain counts, supports 50/75/100 polygon targets plus high-detail 200/300 redraw-probe targets, and exports debug JSON plus Oscar64-friendly signed 12.4 fixed-point yard arrays. | High-detail export support is now enough to feed a standard-hires-only 100/200/300 generated-hole timing PRG. Keep this phase free of AFLI, REU, split-screen, tree stamps, and golfer animation. |
| `generated_hole_standard_hires_probe.prg` | PASS / TIMING VALUES PENDING | Built from `src/c64/game/generated_hole_standard_hires_probe.c`. It uses one dogleg-left course-model draw list from `src/tools/course_model_editor/`, compacted into 300 projected standard-hires quad records so the existing `$4000` screen / `$6000` bitmap layout is preserved. The probe renders real course-model polygons, uses the existing `$D031=15` turbo-wrapped Oscar64 bitmap polygon path, measures 100/200/300 polygons, reports raw CIA ticks plus NTSC elapsed milliseconds/seconds and separate PAL/NTSC frame estimates, and uses raw keyboard-matrix polling after timing. It deliberately does not add AFLI, REU, split-screen, tree stamps, or golfer animation. User reported that it worked on real C64U hardware. | Record the normal `N` and turbo `T` timing rows for 100/200/300 polygons on a repeat run, then use the results to decide whether 200-300 polygon redraws are practical for rich once-per-shot scenes. |
| `afli_probe.prg` | FAIL / INFORMATIVE | User saw very fast flashing, with a thick horizontal line scrolling from top to bottom and repeating. | Display memory setup is probably alive, but the C-driven raster loop is not timing-stable enough for FLI/AFLI. Move the per-raster writes into assembly and schedule each line from the previous raster line. |
| `afli_probe_asm.prg` | FAIL / INFORMATIVE | User reported a similar result to `afli_probe.prg`: fast flashing with a thick horizontal line scrolling top-to-bottom and repeating. | Moving the visible loop from C to inline assembly did not fix raster stability. Next debug pass should verify the FLI scheduling model itself: exact raster start line, `$D011` y-scroll forcing timing, PAL/NTSC line assumptions, badline placement, IRQ vs busy-loop synchronization, and whether a known-good AFLI/FLI routine should be ported instead of improvised. |
| `fli_window_irq_probe.prg` | FAIL / INFORMATIVE | User reported it was still flashing, but the black vertical bar on the left side was visible. The scrolling horizontal line no longer crossed the full screen; it stayed within a range in the upper half. | The display buffers/VIC bank are alive, and rasterirq/windowing constrained the failure region. Next split: prove Oscar64 rasterirq stability in bitmap mode without any FLI `$D011` forcing. |
| `rasterirq_bitmap_bars_probe.prg` | PARTIAL PASS / MOCKUP WRONG | User reported horizontal white/black bars of different thicknesses in the middle, color bands thicker on left/right sides, and slight flashing in roughly the far-left 8-pixel vertical column where colors met. It did not match the mockup. | This no-FLI rasterirq probe did not show the prior full-screen flashing. The mockup overstated interior color-band behavior for standard hires bitmap mode; the visible color-band emphasis on the sides is consistent with border/background color writes. Treat Oscar64 rasterirq as broadly alive, with left-edge timing shimmer to track. |
| `fli_d011_only_irq_probe.prg` | FAIL / INFORMATIVE | User saw many vertical black lines as in the mockup, but many more flashing colored horizontal bands from top to bottom. Also saw a small white rectangle moving within a small range in the upper-left portion of the screen. | The internal wait-for-raster inside the IRQ likely missed its target and stalled inside the ISR for much of a frame. Next probe removes IRQ callouts and schedules each `$D011` write as a direct rasterirq slot. |
| `fli_d011_slots_probe.prg` | PASS / MOCKUP WRONG | User reported this was the first probe without flashing, scrolling, or similar instability. It showed colored horizontal bars from top to bottom and regular vertical black bars, but not exactly like the mockup. | Direct Oscar64 rasterirq `$D011` slots are stable. The previous moving rectangle was caused by the IRQ callout/wait strategy, not by `$D011` writes themselves. Mockups for these low-level raster diagnostics should emphasize stability criteria more than exact band placement. |
| `fli_d011_d018_slots_probe.prg` | FAIL / CRASH | User reported it crashed straight to BASIC `READY.`. | Direct `$D011` slots alone are stable, but dense combined `$D011+$D018` slots are not. Next isolate `$D018` with only a few widely spaced screen-page switches and no FLI `$D011` forcing. |
| `d018_sparse_slots_probe.prg` | PASS / VISUAL OFFSETS | User reported it did not match the mockup, but the screen was stable. Saw a very thin horizontal line on top of a large black column, and wide horizontal color bands on the right side were slightly offset. | Sparse `$D018` page switching is safe and does not crash. The right-side offset suggests `$D018` is being changed during a visible raster line, so only the right side sees the new screen page on that line. Next test schedules `$D018` changes a few rasters earlier. |
| `d018_preline_slots_probe.prg` | PARTIAL / OFFSET PERSISTS | User reported flashing on the lower edge of each color band on the left side. The color bands on the right side were stable but still offset. | Moving `$D018` earlier made the right side stable but did not fix offset and introduced left-edge band-edge flashing. This points to badline fetch alignment rather than just "write earlier." Next probe writes `$D018` one raster before normal bitmap badlines (`raster & 7 == 3` for `$D011=$3B`). |
| `d018_badline_aligned_probe.prg` | PASS / MINOR EDGE ARTIFACT | User reported it was stable with no flashing and seemed expected. Only noted the top white horizontal band missing what looked like one pixel at the left margin, filled by the brown border above. | Badline-aligned sparse `$D018` switching is stable and fixes the prior flashing/offset issue enough for the next AFLI-adjacent step. The tiny left-edge artifact is consistent with border/FLI-bug-style edge timing and should be tracked. |
| `afli_split_slots_probe.prg` | PASS / MOCKUP WRONG | User reported it was completely stable with no flashing. The mockup did not match; user saw two horizontal rows of colored squares, one extending into the left black bar, another in the upper-right, plus a short right-margin bar of a few squares. User felt it may have been correct. | Split `$D018`/`$D011` rasterirq slots are stable over eight AFLI-like test lines. The synthetic pattern/mockup is not reliable for exact visual comparison; continue judging pass/fail by stability and obvious corruption. |
| `afli_split16_slots_probe.prg` | PASS | User reported it was stable and looked correct. Saw four horizontal bars, each a single row of cells with different colored squares, plus one short right-side bar with a few black/red squares. | Split `$D018`/`$D011` rasterirq timing remains stable over 16 AFLI-like lines. Continue scaling the window. |
| `afli_split32_slots_probe.prg` | INVALID / INFORMATIVE | User reported it looked identical or nearly identical to the 16-line probe. Map review showed Oscar64's compiled `rasterirq.c` still used its default 16-slot scheduler arrays (`rasterIRQRows` length `$11`) even though the probe allocated 66 local `RIRQCode` entries. | The local `#define NUM_IRQS 66` before including `<c64/rasterirq.h>` did not propagate into the separately compiled `rasterirq.c`. Builds needing more than 16 scheduler slots must pass `-dNUM_IRQS=<n>` to Oscar64 and verify the generated map. |
| `afli_split32_slots_probe_wide.prg` | PASS / MINOR OFFSETS | User reported it was completely stable and looked almost perfect. Only a few one-pixel-tall rows looked possibly offset, roughly 8 pixels wide, and very minor. | Corrected 32-line split-slot AFLI-like test passed the key hardware criteria. The split `$D018` one-line-before / `$D011` on-line model is stable when Oscar64 `rasterirq.c` is compiled with enough scheduler slots. Remaining artifacts look like row/page-content phase issues, not runaway raster timing. |
| `afli_split64_slots_probe.prg` | PASS / MINOR OFFSETS | User reported it was completely stable. Only a few pixels looked out of place where one color row started in the middle of another, in a small section roughly 3 pixels tall by 8 pixels wide. | Split-slot AFLI-like timing scales to 64 lines on hardware. The remaining artifact is tiny and local, consistent with row/page-content phase alignment rather than runaway raster timing. |
| `afli_split80_slots_probe.prg` | STABLE / NO RASTER COLOR | User reported it was completely stable, but showed only white and black vertical bars with no color at all. | This does not look like an AFLI timing blow-up; it looks like the many-slot rasterirq scheduling model stopped applying the `$D018`/`$D011` color-bank writes. Treat 162 active slots as beyond the practical limit for this diagnostic method until proven otherwise. |
| `afli_split72_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported a brief flash of some colors, then a completely stable screen with black and white vertical bars of different widths. | This further supports a scheduler-scaling limit in the many-slot diagnostic. The color appears during startup/first scheduling, but the oversized slot chain does not sustain raster-scheduled AFLI color. |
| `afli_split68_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported it looked identical to the 72-line result: a brief flash with some color, then stable black and white vertical lines. | This points away from a simple slot-count threshold. Compared with the passing 64-line probe, 68-line and larger probes schedule cleanup rows at or above raster 128. Oscar64's rasterirq code clears `$D011` bit 7 and writes only `$D012`, so rows crossing 127 need special handling. |
| `afli_split80_pre128_probe.prg` | STABLE / COLOR FLASH THEN CYAN-MONOCHROME | User reported a brief flash of color, then stable vertical lines of black and cyan, capped by a thin black horizontal line toward the top. | This disproves the raster-128 boundary as the only cause. Even below raster 128, 162 separate rasterirq slots do not sustain the raster-scheduled color pattern. The slot-chain approach is too large for the planned 80-line band; next bracket tests just beyond the 64-line passing case. |
| `afli_split66_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported a flash of color, then stable black and white vertical lines of different widths. | 66 lines / 134 active slots is beyond the practical one-slot-per-register-write scheduler limit. Since cleanup stayed below raster 128, this confirms the failure is not only high-bit handling. |
| `afli_split65_slots_probe.prg` | STABLE / COLOR FLASH THEN MONOCHROME | User reported the same exact result as the 66-line probe: a flash of color, then stable black and white vertical lines of different widths. | 132 active slots already exceeds the practical one-slot-per-register-write scheduler limit. The passing split-slot ceiling is therefore 64 lines / 130 active slots for this approach. Move to a compact display kernel rather than more scheduler slots. |
| `afli_kernel80_irq_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was completely stable. The vertical lines were interrupted by a very large black rectangle in the upper half of the screen. | The compact-kernel architecture avoids the split-slot scheduler failure, but the visual output is not yet correct. The base bitmap bars are expected to continue outside the 80-line test band; the large black rectangle inside the band needs isolation. |
| `afli_kernel80_d018_only_probe.prg` | PASS / MINOR TOP MARKER | User reported it was completely stable. Only noted a very thin horizontal dark-grey bar capping the top of the vertical lines. | Compact-kernel `$D018` page switching is stable and does not produce the large black rectangle. The thin dark-grey cap is likely the top marker IRQ from the probe, not an AFLI failure. This points the rectangle in the combined compact kernel at `$D011` FLI forcing. |
| `afli_kernel80_d011_only_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was completely stable and the big black rectangle again appeared in the upper half. | `$D011` forcing alone reproduces the rectangle. The issue is not `$D018` page switching; it is either the compact repeated `$D011` write timing or the y-scroll values used to force FLI badlines. |
| `afli_kernel80_d011_const_probe.prg` | PASS / MINOR TOP LINE | User reported it was stable, the black rectangle was gone, and it looked correct. Vertical lines were capped by a thin horizontal black line. | Repeated compact `$D011` writes are safe when `$D011` remains normal hires `$3B`. The large rectangle is specifically caused by varying y-scroll for FLI forcing, not by repeated `$D011` writes. |
| `afli_kernel80_d011_phase3_probe.prg` | STABLE / LARGE BLACK RECTANGLE | User reported it was stable, but the black rectangle in the upper half returned. | Shifting the y-scroll phase to `(Y + 3) & 7` did not fix compact FLI forcing. Next test shortens the compact forced-FLI window to check whether the failure is duration/CPU-pressure related. |
| `afli_kernel32_d011_phase3_probe.prg` | STABLE / SHORT BLACK RECTANGLE | User reported it was completely stable with a black rectangle, but only half the prior height: a wide black horizontal bar toward the top of the screen. | Shortening the forced-FLI window shortened the artifact. The rectangle is directly tied to the active `$D011` y-scroll forcing window, not cumulative instability. Next test moves the `$D011` write earlier in each scanline. |
| `afli_kernel32_d011_early_probe.prg` | STABLE / BLACK RECTANGLE, NO BARS | User reported it was stable, missing horizontal color bars, had a blue border interrupted by a wide black rectangle toward the top, and had white/black vertical lines beneath the rectangle. | Writing the next `$D011` value immediately after `$D012` changes is too early for the current line's badline latch; it removes the intended horizontal bands while the black rectangle remains. Next hold the current value through the latch window before writing the next value. |
| `afli_kernel32_d011_latched_probe.prg` | STABLE / MEDIUM BLACK RECTANGLE, NO BARS | User reported it was stable but had no horizontal color bands: a medium horizontal black rectangle toward the top, blue border interrupted by the black rectangle and below it, then white/black vertical lines of varied width. | Holding the current `$D011` value briefly through the line-start latch and then writing the next value still does not produce correct forced-FLI output. Next use one PRG to sweep all eight `$D011` phase offsets. |
| `afli_d011_phase_sweep_probe.prg` | STABLE / SMALL BLACK RECTANGLE | User reported it was stable. There were horizontal rows of a few different colors on the left and right outside the center area, white/black vertical lines in the center area, and a black rectangle about 3 rows high toward the top. | The all-phase sweep changes the failure shape substantially: the artifact is much smaller than the single-phase 32-line bar. Phase-dependent behavior is real, but the packed bands are too hard to map by eye. Next test separates the phase bands with normal-display gaps. |
| `afli_d011_phase_blocks_probe.prg` | STABLE / FIVE SMALL BLACK BARS | User reported it was stable with five black horizontal bars: three one row high and two two rows high. The center was black/white vertical lines interrupted by the bars. Color bands appeared outside the center toward the top, with a couple slight incorrect-looking offsets, plus two small grey rectangles in the upper half. | Separating phase bands preserves the improved small-artifact behavior but still does not make phase identity clear enough. Next test aligns phase bands to character rows and colors the bitmap attribute rows themselves. |
| `afli_d011_phase_color_rows_probe.prg` | STABLE / MANY ONE-ROW BLACK BARS | User reported a number of one-row black horizontal bars across the middle. The middle had colored rows and some white. Horizontal color bands appeared on the left and right sides, and both sides had slight flashing that looked like a rapid one-pixel shift at the color-band edges. | The colored row map remained stable but still did not identify a clean fixed phase. The side-edge shimmer suggests the loop-counter phase is not the right abstraction. Next test derives y-scroll from the actual `$D012 & 7` value each line. |
| `afli_d011_d012sync_probe.prg` | STABLE / MATCHES VICE | VICE capture and real C64U hardware matched. User confirmed the analyzer-based written description was accurate. The screen showed a blue border/background, colored AFLI-like bands/blocks, and persistent black vertical bar structure, but not the same wide black rectangle as the calibrated D011-only failure. | Uses one 80-line compact kernel and writes `$D011 = ($D012 & 7) | $38` for each forced-FLI line. Gate 0A is useful: continue with analyzer-backed comparison across the compact AFLI/raster probe subset before deciding whether to keep tuning or port a known-good FLI/AFLI kernel. |
| `afli_d011_d012sync_d018_probe.prg` | STABLE / MATCHES VICE | VICE capture and real C64U hardware were identical by user report. Analyzer found no recurrence of the calibrated wide black rectangle, retained a 14-color palette, useful AFLI-like color bands/blocks, and stable vertical bar structure. | The combined compact-kernel path passes the integration gate. Continue compact-kernel work from this combined D012-derived `$D011` + compact `$D018` baseline instead of porting a known-good PAL FLI/AFLI kernel yet. |
| `afli_8bank_stripe_probe.prg` | STABLE / MATCHES VICE | VICE 20M capture retained a 14-color palette, showed deliberate screen-bank stripe color variation, had low black coverage, no analyzer-detected shifted bands, and did not reproduce the calibrated wide black rectangle. User compared real C64U hardware against the open VICE window and reported it looked identical. | This passed the synthetic 8-screen-bank AFLI stripe gate and led to the left-edge characterization probe. |
| `afli_left_edge_probe.prg` | STABLE / MATCHES VICE | Built from the 8-bank stripe baseline with explicit left-edge reference markers and known-safe comparison markers. VICE 20M analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. User compared real C64U hardware against the open VICE window and reported it was identical. | The left-edge FLI/artifact zone is predictable enough under the compact D012-derived `$D011` + `$D018` kernel and was used as the baseline for the hardware-sprite overlay probe. |
| `afli_sprite_overlay_probe.prg` | STABLE / MATCHES VICE | Built from the left-edge baseline with the same compact D012-derived `$D011` plus `$D018` kernel and preserved left-edge marker content. VICE 20M analyzer retained a 15-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_left_edge_probe_20m.png` was localized to the sprite area. User compared real C64U hardware against the open VICE window and reported it was identical. | Hardware sprites remain usable over the compact AFLI display baseline. Proceed to the next sprite integration step with static gameplay-layout sprites before animation or multiplexing. |
| `afli_gameplay_sprite_layout_probe.prg` | STABLE / MATCHES VICE | Built from the sprite-overlay baseline with the same compact D012-derived `$D011` plus `$D018` kernel and preserved left-edge marker content. VICE 20M analyzer retained a 15-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_sprite_overlay_probe_20m.png` was localized to `[99, 75, 291, 210]`, matching the gameplay sprite layout area. User compared real C64U hardware against the open VICE window and reported it was identical. | The representative static gameplay sprite budget is viable over the compact AFLI display baseline. Proceed to a sprite phase-transition probe before adding animation, multiplexing, or REU restore logic. |
| `afli_sprite_phase_transition_probe.prg` | STABLE / MATCHES VICE | Built from the gameplay sprite layout baseline with the same compact D012-derived `$D011` plus `$D018` kernel, preserved left-edge marker content, and valid sprite pointers across all eight AFLI screen RAM pages. VICE 20M analyzer retained a 15-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_gameplay_sprite_layout_probe_20m.png` changed `2.4921%` of pixels and was bounded to `[99, 45, 218, 174]`, matching the sprite phase state area. User compared real C64U hardware against the open VICE window and reported it was identical. | Static sprite enable/layout state transitions are viable over the compact AFLI display baseline. Proceed to simple sprite animation timing before REU-backed bake/restore proof. |
| `afli_sprite_animation_timing_probe.prg` | STABLE / MATCHES VICE | Built from the sprite phase-transition baseline with the same compact D012-derived `$D011` plus `$D018` kernel, preserved left-edge marker content, and valid sprite pointers across all eight AFLI screen RAM pages. The first attempt rewrote live sprite bytes and appeared static/unclear on hardware, so the final hardware-passing build keeps sprite data stable and animates by changing sprite positions/colors using a `$D011` raster-high-bit frame wait. VICE 20M analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_sprite_phase_transition_probe_20m.png` changed `2.5343%` of pixels and was bounded to `[95, 83, 291, 174]`, matching the sprite animation area. User saw movement in VICE, then confirmed the same animation worked on real C64U hardware. | Simple sprite animation timing is viable over the compact AFLI display baseline. Proceed next to REU-backed bake/restore proof; defer sprite multiplexing. |
| `afli_reu_bake_restore_probe.prg` | STABLE / MATCHES VICE | Built from `afli_sprite_animation_timing_probe.c` with the same compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, and simple sprite position/color animation timing. Adds a deliberately tiny REU-backed background proof: one 8-byte bitmap cell is stashed to REU, overwritten as a baked marker, then fetched back on alternating frame bands. VICE was run with `-reu -reusize 16384` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_sprite_animation_timing_probe_20m.png` changed `0.9622%` of pixels and was bounded to `[95, 45, 167, 173]`; diff versus the calibrated D011-only failure changed `89.8744%`. User reran visible VICE with REU enabled and confirmed the matching real C64U run worked. | Tiny REU-backed bitmap bake/restore is viable over the compact AFLI + gameplay sprite baseline. Full AFLI-region restore remains unproven: direct STASH from live AFLI screen-page bytes caused a VICE drop to BASIC during bracketing, so the next step should isolate screen-page/color-byte restore with staging or a safer transfer pattern before scaling region size. |
| `afli_reu_color_byte_restore_probe.prg` | STABLE / MATCHES VICE | Built from `afli_reu_bake_restore_probe.c` with the same compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, sprite position/color animation, and the existing one-cell bitmap REU bake/restore proof. Adds exactly one staged AFLI screen-page color-byte restore proof: the eight color bytes for visible cell row 6, col 30 are copied from live screen pages into ordinary RAM staging at `$3000`, stashed to REU at `$020100`, locally overwritten as a color marker, fetched back into staging, and CPU-copied back to the eight live screen pages. VICE was run with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_reu_bake_restore_probe_20m.png` changed `0.7008%` of pixels and was bounded to `[91, 45, 167, 173]`; diff versus the calibrated D011-only failure changed `89.8782%`. User compared the visible VICE run and real C64U hardware and reported they were identical. | Staged AFLI screen-page/color-byte REU restore is viable for one cell. VICE remains predictive for this staged safe-transfer path after hardware comparison. Do not return to direct live-screen-page STASH; next scaling should remain staged and incremental. |
| `afli_reu_color_row_restore_probe.prg` | STABLE / MATCHES VICE | Built from `afli_reu_color_byte_restore_probe.c` with the exact compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, sprite position/color animation, and the existing one-cell bitmap REU bake/restore proof. Scales only the staged AFLI screen-page color-byte restore from one cell to four adjacent cells on row 6, cols 28-31: 32 bytes are copied from live screen pages to ordinary RAM staging at `$3000`, STASHed/FETCHed through REU at `$020100`, and CPU-copied back to the eight live screen pages. VICE was run with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_reu_color_byte_restore_probe_20m.png` changed `1.2714%` of pixels and was bounded to `[91, 45, 167, 173]`; diff versus `afli_reu_bake_restore_probe_20m.png` changed `0.9928%` bounded to `[95, 45, 159, 173]`; diff versus the calibrated D011-only failure changed `89.839%`. User compared the visible VICE run and real C64U hardware and reported they were identical. | Four-cell staged AFLI screen-page/color-byte REU restore is viable. Continue staged incremental scaling next to eight cells on one row. Do not STASH directly from live AFLI screen pages. |
| `afli_reu_color_8cell_row_restore_probe.prg` | STABLE / MATCHES VICE | Built from `afli_reu_color_row_restore_probe.c` with the exact compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, sprite position/color animation, and the existing one-cell bitmap REU bake/restore proof. Scales only the staged AFLI screen-page color-byte restore from four cells to eight adjacent cells on row 6, cols 28-35: 64 bytes are copied from live screen pages to ordinary RAM staging at `$3000`, STASHed/FETCHed through REU at `$020100`, and CPU-copied back to the eight live screen pages. VICE was run with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_reu_color_row_restore_probe_20m.png` changed `0.0613%` of pixels and was bounded to `[128, 45, 159, 50]`; diff versus `afli_reu_color_byte_restore_probe_20m.png` changed `1.2102%` bounded to `[91, 45, 167, 173]`; diff versus `afli_reu_bake_restore_probe_20m.png` changed `0.9316%` bounded to `[95, 105, 148, 173]`; diff versus the calibrated D011-only failure changed `89.816%`. User compared the visible VICE run and real C64U hardware and reported it worked. | Eight-cell staged AFLI screen-page/color-byte REU restore is viable. Continue staged incremental scaling next to a small 4x2-cell rectangle. Do not STASH directly from live AFLI screen pages. |
| `afli_reu_color_4x2_restore_probe.prg` | STABLE / MATCHES VICE | Built from `afli_reu_color_8cell_row_restore_probe.c` with the exact compact D012-derived `$D011` plus `$D018` kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, sprite position/color animation, and the existing one-cell bitmap REU bake/restore proof. Scales only the staged AFLI screen-page color-byte restore shape from one 8-cell row to a 4x2 visible-cell rectangle at row 6, cols 28-31 over two rows: 64 bytes are copied from live screen pages to ordinary RAM staging at `$3000`, STASHed/FETCHed through REU at `$020100`, and CPU-copied back to the eight live screen pages. VICE was run with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_reu_color_8cell_row_restore_probe_20m.png` changed `0.0%`; diff versus `afli_reu_color_row_restore_probe_20m.png` changed `0.0613%` bounded to `[128, 45, 159, 50]`; diff versus `afli_reu_color_byte_restore_probe_20m.png` changed `1.2102%` bounded to `[91, 45, 167, 173]`; diff versus `afli_reu_bake_restore_probe_20m.png` changed `0.9316%` bounded to `[95, 105, 148, 173]`; diff versus the calibrated D011-only failure changed `89.816%`. User compared the visible VICE run and real C64U hardware and reported they were identical. | 4x2 staged AFLI screen-page/color-byte REU restore is viable. Proceed next to combined bitmap plus screen-page restore for the same 4x2 rectangle. Do not STASH directly from live AFLI screen pages. |
| `afli_reu_4x2_bitmap_color_restore_probe.prg` | STABLE / VICE ACCEPTED | Built from `afli_reu_color_4x2_restore_probe.c` with the exact compact D012-derived `$D011` plus compact `$D018` 8-bank kernel, left-edge marker content, valid sprite pointers across all eight AFLI screen RAM pages, representative gameplay phases, sprite position/color animation, the one-cell bitmap REU bake/restore proof, and the staged 4x2 screen-page/color-byte restore proof. Adds only the matching 4x2 visible-cell bitmap bytes for row 6, cols 28-31 across two visible rows: 64 bitmap bytes are copied from live bitmap memory to ordinary RAM staging at `$3100`, STASHed/FETCHed through REU at `$020200`, and CPU-copied back to live bitmap memory. Color bytes remain separately staged at `$3000` and REU `$020100`. VICE was run with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer retained a 14-color palette, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Diff versus `afli_reu_color_4x2_restore_probe_20m.png` changed `0.1149%`, bounded to `[56, 84, 71, 99]`; diff versus `afli_reu_color_8cell_row_restore_probe_20m.png` changed `0.1149%`, bounded to `[56, 84, 71, 99]`; diff versus `afli_reu_color_row_restore_probe_20m.png` changed `0.1762%`, bounded to `[56, 45, 159, 99]`; diff versus `afli_reu_color_byte_restore_probe_20m.png` changed `1.3251%`, bounded to `[56, 45, 167, 173]`; diff versus `afli_reu_bake_restore_probe_20m.png` changed `1.0465%`, bounded to `[56, 84, 148, 173]`; diff versus the calibrated D011-only failure changed `89.793%`. User inspected the visible VICE run and reported it looked correct. Because repeated prior probes have matched real C64U hardware, this same-pattern staged restore step is accepted from VICE unless a future probe changes the hardware interaction model. | Combined 4x2 bitmap plus staged AFLI screen-page/color-byte REU restore is viable in VICE. Continue with same-pattern staged scaling without requiring hardware retest until a significant factor changes. |
| `afli_reu_4x2_bitmap_color_simple_probe.prg` | STABLE / VICE ACCEPTED | Built from `afli_reu_4x2_bitmap_color_restore_probe.c` with the exact compact D012-derived `$D011` plus compact `$D018` 8-bank kernel and the same 4x2 staged restore model. It keeps row 6, cols 28-31 over two visible rows; color bytes are staged at `$3000` and REU `$020100`, bitmap bytes are staged at `$3100` and REU `$020200`, and REU STASH/FETCH touches only ordinary RAM staging buffers. The probe removes the busy left-edge stress scene and sprite animation, preserves valid sprite pointers across all eight AFLI screen RAM pages, and disables sprites so the visual is a simplified restore diagnostic: a cyan/red temporary-marker sample and a restored 4x2 target on a mostly quiet background. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer reported a 15-color palette, no likely shifted bands, and no calibrated wide black rectangle. Repeat 20M capture diffed `0.0%` against the first capture. Diffs versus the prior busy combined/color/bake baselines are broad by design (`~43%`) because the screen presentation was intentionally simplified; diff versus the calibrated D011-only failure changed `70.1919%`. User inspected live VICE and reported slight flicker toward the top plus a stable offset in a tall grey guide column near the left-middle/lower transition. | The simplified diagnostic passes the analyzer and is stable enough to use before scaling staged restore regions, but the remaining tall grey guide columns are visually distracting. Next cleanup should remove those columns and leave only the temporary-marker sample plus restored 4x2 target before increasing the restore size. |
| `afli_reu_4x2_bitmap_color_cleanup_probe.prg` | STABLE / VISUAL CLEANUP INCOMPLETE | Built from `afli_reu_4x2_bitmap_color_simple_probe.c` for the grey-column cleanup pass. It kept the same 4x2 staged restore geometry, color staging at `$3000`, bitmap staging at `$3100`, REU color address `$020100`, REU bitmap-rect address `$020200`, and ordinary-RAM-only REU STASH/FETCH. It kept sprites disabled and preserved valid sprite pointer bytes across all eight AFLI screen pages by pointing them at blank block `0`. The probe cleared the bitmap, screen pages, color RAM, sprite data, and a `$3F00-$3FFF` guard page, and removed the diagnostic border-color stripe cycle. VICE ran with `-reu -reusize 16384 -autostartprgmode 1` at 20M cycles. Analyzer reported a 6-color palette, no likely shifted bands, no calibrated wide black rectangle, and a repeat 20M capture diff of `0.0%`. However, persistent light-grey vertical regions remained at approximately `x=32..55, y=52..210` and `x=104..119, y=53..210`. | This probe is stable but does not meet the human-readable cleanup criterion. Do not scale staged restore regions from this visual baseline yet. Next isolate whether the grey columns are unavoidable compact AFLI/FLI edge exposure, screen-page tail/pointer exposure, or another page-boundary artifact. |

## Required C64U Turbo Setting

For software-controlled turbo through `$D031`, set the C64U menu:

```text
Turbo Control: U64 Turbo Registers
```

The official Ultimate documentation says `$D031` is available only when Turbo Control is set to `U64 Turbo Registers` or `Turbo Enable Bit`; otherwise it reads `$FF` and software writes are ignored.

Project preference:

- Use **U64 Turbo Registers** for C64 Golf because it lets software choose the exact speed index through `$D031`.
- Avoid **Manual** for software-controlled tests. In Manual mode, menu settings control speed and register writes do not change it.
- `Turbo Enable Bit` can also expose turbo control, but it is better for on/off behavior through `$D030`; `U64 Turbo Registers` is clearer for explicit speed testing.

Reference: `https://1541u-documentation.readthedocs.io/en/latest/config/turbo_mode.html`

## Memory Map Lessons

The first polygon/turbo graphics tests used:

```text
screen RAM: $0400
bitmap:     $2000
```

That was unsafe for Oscar64 builds that link in 3D and bitmap helpers. The generated maps showed the program extending past `$2000`, so clearing the bitmap overwrote live code/data.

Current safe convention for standalone hires bitmap proofs:

```text
screen RAM: $4000 or $5000, depending on PRG size
bitmap:     $6000
VIC bank:   bank 1 ($4000-$7FFF)
```

This is not automatically the final game memory map. It is the current proof-program convention until a formal memory-map contract exists.

Required follow-up:

- Add a host-side map verifier before expanding graphics proofs.
- Fail validation if PRG code/data/BSS overlaps display buffers, staging buffers, sprite data, resident helpers, or stack regions.
- Use generated `.map` files as authority, not assumptions from source size.
- `terrain_landmark_probe.prg` grew past `$4000`, so its screen RAM was moved to `$5000` while keeping bitmap RAM at `$6000`.

## Graphics Lessons

What is proven:

- Oscar64 can enter hires bitmap mode on C64U hardware.
- `bm_polygon_fill` works for fixed 2D screen-space polygons.
- Oscar64 `vector3d` projection works well enough to draw a 3D wireframe on hardware.
- Filled polygons using projected 3D coordinates work on hardware.
- Terrain-shaped projected fills were close to the intended terrain layout on hardware.
- Vector-drawn calibration labels work on hardware.
- View-space terrain landmark placement is calibrated well enough for the next graphics layer.
- Painter-sorted overlapping terrain shapes render visibly on hardware.
- Manual camera/view matrix setup renders terrain correctly on hardware.
- VIC bank 1 display buffers at `$4000/$6000` are viable for proof programs.

What is not proven yet:

- AFLI display setup and AFLI write mapping.
- The cause of the projection probe's slight horizontal asymmetry and the filled probe's right-shifted middle rectangle.
- Final label/landmark spacing for dense diagnostic screens, including the `WFB` cluster seen in the painter-sort probe.

Completed graphics projection probe:

1. Draw fixed 2D axes/grid in bitmap mode.
2. Project a small number of known 3D points.
3. Draw dots or tiny crosses at projected coordinates.
4. Print or encode projected coordinates for sanity.
5. Only after that, fill projected polygons.

Current probe file:

- Source: `src/c64/game/projection_probe.c`
- Build output: `build/projection_probe.prg`
- USB test file: `projection_probe.prg`
- Expected visual result: title text, centered crosshair, a large near rectangle connected to a smaller far rectangle, depth connector lines, and several projected point crosses.
- Hardware result: PASS, with a noted left/right asymmetry in two horizontal bars.

Completed filled projection probe:

- Source: `src/c64/game/filled_projection_probe.c`
- Build output: `build/filled_projection_probe.prg`
- USB test file: `filled_projection_probe.prg`
- Hardware result: PASS. The result looked like three horizontal rectangles because the test quads were parallel to the camera plane.

Completed terrain probe:

- Source: `src/c64/game/terrain_probe.c`
- Build output: `build/terrain_probe.prg`
- USB test file: `terrain_probe.prg`
- Hardware result: PARTIAL PASS / close visual match.

Next graphics test:

- Run `terrain_landmark_probe.prg`, a terrain probe with labels and landmark geometry so deviations can be described unambiguously.
- Source: `src/c64/game/terrain_landmark_probe.c`
- Build output: `build/terrain_landmark_probe.prg`
- USB test file: `terrain_landmark_probe.prg`
- Current build uses vector-drawn labels and no `bm_put_string()` calls, after the first build showed only crosses/solid blocks and a long top white bar.
- Hardware result: PASS for label visibility and calibration against the intended layout.

Next graphics test:

- Run `painter_sort_probe.prg`, a painter-sorting terrain probe with overlapping terrain-like shapes.
- Source: `src/c64/game/painter_sort_probe.c`
- Build output: `build/painter_sort_probe.prg`
- USB test file: `painter_sort_probe.prg`
- Current build uses green foreground on black background, plus black backing boxes behind vector labels so `F` and `G` remain visible over solid terrain.
- Hardware result: PASS; user saw `G` and `WFB`.

Next graphics test:

- Run `camera_view_probe.prg`, which reintroduces camera/view matrix setup while keeping painter-sorted terrain, green/black output, and vector labels.
- Source: `src/c64/game/camera_view_probe.c`
- Build output: `build/camera_view_probe.prg`
- USB test file: `camera_view_probe.prg`
- Hardware result: PASS.

Next graphics test:

- Debug AFLI/FLI raster setup before building more gameplay display probes.
- Failed sources to inspect:
  - `src/c64/game/afli_probe.c`
  - `src/c64/game/afli_probe_asm.c`
- Both probes used 8 screen RAM pages at `$4000,$4400,...,$5C00` and bitmap RAM at `$6000`.
- Both probes were expected to show thin one-pixel horizontal color stripes with black vertical divider columns.
- Actual hardware result for both was fast flashing plus a thick horizontal line scrolling from top to bottom and repeating.
- Treat this as a raster-timing/scheduling bug, not yet proof that AFLI is infeasible.
- New diagnostic to run next:
  - Source: `src/c64/game/fli_window_irq_probe.c`
  - Build output: `build/fli_window_irq_probe.prg`
  - USB test file: `fli_window_irq_probe.prg`
  - Result: FAIL / INFORMATIVE. Still flashed, but the left black vertical bar was visible and the moving horizontal band stayed confined to a range in the upper half.
  - Interpretation: display memory setup is alive; rasterirq scheduling/windowing narrowed the failure but did not stabilize the FLI cadence.
- New diagnostic to run next:
  - Source: `src/c64/game/rasterirq_bitmap_bars_probe.c`
  - Build output: `build/rasterirq_bitmap_bars_probe.prg`
  - USB test file: `rasterirq_bitmap_bars_probe.prg`
  - Purpose: verify Oscar64 rasterirq stability in normal hires bitmap mode with no FLI `$D011` forcing.
  - Result: PARTIAL PASS / MOCKUP WRONG. The screen did not match the mockup, but also did not show the earlier full-screen flashing. User saw central horizontal white/black bars, color bands stronger at the left/right sides, and slight far-left vertical shimmer where colors met.
  - Interpretation: standard hires rasterirq scheduling is broadly working; the mockup was inaccurate for border/background writes in hires bitmap mode. Continue tracking the left-edge shimmer, but focus the AFLI blocker on FLI badline forcing.
- New diagnostic to run next:
  - Source: `src/c64/game/fli_d011_only_irq_probe.c`
  - Build output: `build/fli_d011_only_irq_probe.prg`
  - USB test file: `fli_d011_only_irq_probe.prg`
  - Purpose: test `$D011` FLI badline forcing only, using one screen page, disabled CIA IRQs, and Oscar64's non-KERNAL raster IRQ path.
  - Result: FAIL / INFORMATIVE. User saw vertical black lines, many flashing colored horizontal bands from top to bottom, and a small white rectangle moving in the upper-left.
  - Interpretation: the IRQ callout probably missed its target raster and waited almost a full frame inside the ISR. Do not use an unbounded exact-raster wait inside raster IRQ callouts.
- New diagnostic to run next:
  - Source: `src/c64/game/fli_d011_slots_probe.c`
  - Build output: `build/fli_d011_slots_probe.prg`
  - USB test file: `fli_d011_slots_probe.prg`
  - Purpose: test closely spaced `$D011` writes as direct Oscar64 rasterirq slots, with no IRQ callout and no internal raster wait.
  - Result: PASS / MOCKUP WRONG. This was the first probe without flashing or scrolling. User saw colored horizontal bars from top to bottom and consistent regular vertical black bars; the exact mockup was inaccurate.
  - Interpretation: direct rasterirq `$D011` slots are stable. Avoid IRQ callouts with unbounded raster waits for FLI.
- New diagnostic to run next:
  - Source: `src/c64/game/fli_d011_d018_slots_probe.c`
  - Build output: `build/fli_d011_d018_slots_probe.prg`
  - USB test file: `fli_d011_d018_slots_probe.prg`
  - Purpose: reintroduce `$D018` AFLI screen-page switching while keeping the stable direct rasterirq slot strategy.
  - Result: FAIL / CRASH. It crashed straight to BASIC `READY.`
  - Interpretation: dense combined `$D011+$D018` direct slots are unsafe as written. Isolate `$D018` before retrying full AFLI timing.
- New diagnostic to run next:
  - Source: `src/c64/game/d018_sparse_slots_probe.c`
  - Build output: `build/d018_sparse_slots_probe.prg`
  - USB test file: `d018_sparse_slots_probe.prg`
  - Purpose: test sparse `$D018` screen-page switching with `$D011` held normal and no FLI badline forcing.
  - Result: PASS / VISUAL OFFSETS. It stayed stable and did not crash. User saw a thin horizontal line over a large black column and wide horizontal color bands on the right side that were slightly offset.
  - Interpretation: `$D018` switching itself is safe. The offset likely comes from changing `$D018` during an active visible raster line.
- New diagnostic to run next:
  - Source: `src/c64/game/d018_preline_slots_probe.c`
  - Build output: `build/d018_preline_slots_probe.prg`
  - USB test file: `d018_preline_slots_probe.prg`
  - Purpose: schedule sparse `$D018` screen-page switches a few raster lines earlier than the intended visible bands.
  - Result: PARTIAL / OFFSET PERSISTS. User saw flashing on the lower edge of each color band on the left; right-side color bands were stable but still offset.
  - Interpretation: generic preline timing is not enough. `$D018` page switches need to respect normal bitmap badline/screen-fetch timing.
- New diagnostic to run next:
  - Source: `src/c64/game/d018_badline_aligned_probe.c`
  - Build output: `build/d018_badline_aligned_probe.prg`
  - USB test file: `d018_badline_aligned_probe.prg`
  - Purpose: schedule sparse `$D018` page switches one raster before normal bitmap badlines with `$D011=$3B`.
  - Result: PASS / MINOR EDGE ARTIFACT. Stable, no flashing, and visually as expected except the top white band seemed to miss a single pixel at the left margin, filled by the brown border above.
  - Interpretation: badline-aligned sparse `$D018` switching is the correct model for stable page changes. Track tiny left-edge artifacts separately.
- New diagnostic to run next:
  - Source: `src/c64/game/afli_split_slots_probe.c`
  - Build output: `build/afli_split_slots_probe.prg`
  - USB test file: `afli_split_slots_probe.prg`
  - Purpose: combine `$D018` and `$D011` using separate rasterirq slots rather than a dense same-slot write bundle.
  - Result: PASS / MOCKUP WRONG. Completely stable, no flashing. Visual did not match mockup but looked plausibly correct for the synthetic AFLI-like pattern.
  - Interpretation: split `$D018`/`$D011` slots are stable over 8 test lines. Scale the window carefully.
- New diagnostic to run next:
  - Source: `src/c64/game/afli_split16_slots_probe.c`
  - Build output: `build/afli_split16_slots_probe.prg`
  - USB test file: `afli_split16_slots_probe.prg`
  - Purpose: scale the stable split-slot AFLI-like timing from 8 lines to 16 lines.
  - Result: PASS. Stable and looked correct. User saw four horizontal single-cell rows with differently colored squares and one short right-side bar with black/red squares.
  - Interpretation: split-slot timing scales to 16 AFLI-like lines.
- New diagnostic to run next:
  - Source: `src/c64/game/afli_split32_slots_probe.c`
  - Build output: `build/afli_split32_slots_probe.prg`
  - USB test file: `afli_split32_slots_probe.prg`
  - Purpose: scale the stable split-slot AFLI-like timing from 16 lines to 32 lines.
  - Result: INVALID / INFORMATIVE. It looked identical or nearly identical to the 16-line probe.
  - Interpretation: map review showed the scheduler tables stayed at the Oscar64 default 16 slots. The source-level `#define NUM_IRQS 66` did not affect the separately compiled `rasterirq.c`.
- Corrected diagnostic:
  - Source: `src/c64/game/afli_split32_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=66`
  - Build output: `build/afli_split32_slots_probe_wide.prg`
  - USB test file: `afli_split32_slots_probe_wide.prg`
  - Purpose: rerun the 32-line split-slot AFLI-like timing with correctly sized Oscar64 rasterirq scheduler tables.
  - Result: PASS / MINOR OFFSETS. Completely stable and almost perfect, with only a few very minor one-pixel-tall possible offsets roughly 8 pixels wide.
  - Interpretation: corrected split-slot timing scales to 32 lines when Oscar64 `rasterirq.c` is compiled with the larger `NUM_IRQS` value.
- Diagnostic:
  - Source: `src/c64/game/afli_split64_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=132`
  - Build output: `build/afli_split64_slots_probe.prg`
  - USB test file: `afli_split64_slots_probe.prg`
  - Purpose: scale the stable split-slot AFLI-like timing from 32 lines to 64 lines.
  - Result: PASS / MINOR OFFSETS. Completely stable, with only a tiny local artifact roughly 3 pixels tall by 8 pixels wide where a color row appeared to start inside another.
  - Interpretation: split-slot timing scales to 64 lines. The artifact is local enough to debug later as content/phase alignment rather than treating the raster model as failed.
  - Build note: this probe uses 130 slots, but the build uses `-dNUM_IRQS=132` because Oscar64's rasterirq sort implementation is safer with a table size divisible by four. The generated map verifies the larger scheduler arrays.
- Diagnostic:
  - Source: `src/c64/game/afli_split80_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=164`
  - Build output: `build/afli_split80_slots_probe.prg`
  - USB test file: `afli_split80_slots_probe.prg`
  - Purpose: scale the stable split-slot AFLI-like timing from 64 lines to 80 lines, the approximate planned gameplay sky-band height.
  - Result: STABLE / NO RASTER COLOR. Completely stable, but showed only white and black vertical bars with no color at all.
  - Interpretation: 80 lines via 162 separate rasterirq slots exceeds the practical scaling of this diagnostic method. AFLI should not yet be considered infeasible; the likely next architecture is a compact 80-line display kernel entered from a raster IRQ rather than one IRQ slot per register write.
  - Build note: this probe uses 162 slots, but the build uses `-dNUM_IRQS=164` to keep Oscar64's rasterirq scheduler table size divisible by four. The generated map verifies 165 row entries and 164 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_split72_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=148`
  - Build output: `build/afli_split72_slots_probe.prg`
  - USB test file: `afli_split72_slots_probe.prg`
  - Purpose: bracket the slot-scheduler limit between the passing 64-line probe and the monochrome 80-line probe.
  - Result: STABLE / COLOR FLASH THEN MONOCHROME. A brief flash of some colors, then stable black and white vertical bars of different widths.
  - Interpretation: 72 lines via 146 separate rasterirq slots is also beyond the practical scaling limit of this diagnostic method.
  - Build note: this probe uses 146 slots, with `-dNUM_IRQS=148` to keep the scheduler table size divisible by four. The generated map verifies 149 row entries and 148 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_split68_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=140`
  - Build output: `build/afli_split68_slots_probe.prg`
  - USB test file: `afli_split68_slots_probe.prg`
  - Purpose: bracket the slot-scheduler limit between the passing 64-line probe and the monochrome 72-line probe.
  - Result: STABLE / COLOR FLASH THEN MONOCHROME. It looked identical to the 72-line result: brief color at startup, then stable black and white vertical lines.
  - Interpretation: the common failing boundary is likely not slot count alone. The 64-line probe restores normal mode below raster 128; the 68-line and larger probes restore at or above 128. Oscar64 rasterirq clears `$D011` bit 7 and writes only `$D012`, so this library path does not directly schedule rows 128+.
  - Build note: this probe uses 138 slots, with `-dNUM_IRQS=140` to keep the scheduler table size divisible by four. The generated map verifies 141 row entries and 140 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_split80_pre128_probe.c`
  - Build command includes: `-dNUM_IRQS=164`
  - Build output: `build/afli_split80_pre128_probe.prg`
  - USB test file: `afli_split80_pre128_probe.prg`
  - Purpose: repeat the 80-line/162-slot scheduler stress while keeping all scheduled rows below raster 128.
  - Result: STABLE / COLOR FLASH THEN CYAN-MONOCHROME. Brief color flash, then stable black/cyan vertical lines with a thin black horizontal cap toward the top.
  - Interpretation: the 80-line failure is not only caused by crossing raster 128. The one-slot-per-register-write scheduler model is too large at 162 active slots.
  - Build note: this probe uses 162 slots, with `-dNUM_IRQS=164`; the generated map verifies 165 row entries and 164 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_split66_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=136`
  - Build output: `build/afli_split66_slots_probe.prg`
  - USB test file: `afli_split66_slots_probe.prg`
  - Purpose: bracket the practical many-slot limit just above the passing 64-line probe while keeping all scheduled rows below 128.
  - Result: STABLE / COLOR FLASH THEN MONOCHROME. A flash of color, then stable black and white vertical lines of different widths.
  - Interpretation: 134 active slots is beyond the practical limit of this diagnostic scheduler model, independent of raster 128 high-bit handling.
  - Build note: this probe uses 134 slots, with `-dNUM_IRQS=136`; the generated map verifies 137 row entries and 136 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_split65_slots_probe.c`
  - Build command includes: `-dNUM_IRQS=136`
  - Build output: `build/afli_split65_slots_probe.prg`
  - USB test file: `afli_split65_slots_probe.prg`
  - Purpose: bracket the practical many-slot limit between the passing 64-line/130-slot probe and the failing 66-line/134-slot probe.
  - Result: STABLE / COLOR FLASH THEN MONOCHROME. Same exact result as 66 lines: color flash, then stable black and white vertical lines.
  - Interpretation: 132 active slots already fails. The practical split-slot scheduler ceiling is the passing 64-line / 130-active-slot probe.
  - Build note: this probe uses 132 slots and leaves spare scheduler entries under `-dNUM_IRQS=136`; the generated map verifies 137 row entries and 136 low/high address entries.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel80_irq_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel80_irq_probe.prg`
  - USB test file: `afli_kernel80_irq_probe.prg`
  - Purpose: test an 80-line AFLI-like display kernel entered from one Oscar64 raster IRQ, avoiding the oversized one-slot-per-register-write schedule.
  - Result: STABLE / LARGE BLACK RECTANGLE. Completely stable, but vertical lines were interrupted by a very large black rectangle in the upper half.
  - Interpretation: compact-kernel entry and per-raster advancement are stable enough to pursue, but the combined `$D018`/`$D011` kernel's display contents/timing are not correct yet. The base vertical bars are expected outside the kernel band; the large rectangle is not final expected output.
  - Build note: this uses only four Oscar64 scheduler slots. The 80-line inline assembly kernel waits for raster transitions rather than exact absolute raster lines, reducing the chance of a missed-line frame stall.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel80_d018_only_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel80_d018_only_probe.prg`
  - USB test file: `afli_kernel80_d018_only_probe.prg`
  - Purpose: isolate the compact kernel's `$D018` page switching from `$D011` FLI badline forcing.
  - Result: PASS / MINOR TOP MARKER. Completely stable. Only visible issue was a very thin dark-grey horizontal bar capping the top of the vertical lines.
  - Interpretation: the compact `$D018` page-switching path is stable. The large rectangle in the combined compact kernel is likely caused by `$D011` FLI forcing, not by compact-kernel entry or `$D018` switching.
  - Build note: this uses the same compact-kernel entry shape but removes per-line `$D011` forcing.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel80_d011_only_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel80_d011_only_probe.prg`
  - USB test file: `afli_kernel80_d011_only_probe.prg`
  - Purpose: isolate compact-kernel `$D011` FLI forcing from `$D018` page switching.
  - Result: STABLE / LARGE BLACK RECTANGLE. Completely stable, and the big black rectangle again appeared in the upper half.
  - Interpretation: the rectangle is caused by the compact `$D011` path. Next isolate whether it is caused by changing y-scroll for FLI forcing or by repeated `$D011` writes in the compact loop.
  - Build note: the top marker IRQ uses black border/background to avoid the dark-grey cap from the prior probe.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel80_d011_const_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel80_d011_const_probe.prg`
  - USB test file: `afli_kernel80_d011_const_probe.prg`
  - Purpose: keep compact per-line `$D011` writes but hold `$D011` at normal hires `$3B`.
  - Result: PASS / MINOR TOP LINE. Stable, no black rectangle, and looked correct. Vertical lines were capped by a thin horizontal black line.
  - Interpretation: repeated compact `$D011` writes are safe. The black rectangle is caused by the y-scroll variation used for FLI forcing.
  - Build note: same compact-kernel entry shape, no `$D018` switching, no y-scroll variation.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel80_d011_phase3_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel80_d011_phase3_probe.prg`
  - USB test file: `afli_kernel80_d011_phase3_probe.prg`
  - Purpose: tune compact `$D011` FLI forcing by matching the y-scroll low bits to the expected raster phase, `(Y + 3) & 7`.
  - Result: STABLE / LARGE BLACK RECTANGLE. Stable, but the black rectangle in the upper half returned.
  - Interpretation: phase shifting the compact y-scroll forcing is not enough. Test a shorter compact FLI window to distinguish per-line timing from cumulative/duration pressure.
  - Build note: same compact-kernel entry shape, no `$D018` switching, y-scroll variation phase shifted from the failing `Y & 7` pattern.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel32_d011_phase3_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel32_d011_phase3_probe.prg`
  - USB test file: `afli_kernel32_d011_phase3_probe.prg`
  - Purpose: keep the same compact `$D011` phase-3 forcing path but reduce the forced-FLI duration from 80 lines to 32.
  - Result: STABLE / SHORT BLACK RECTANGLE. Completely stable, but the rectangle remained as a wide black horizontal bar toward the top of the screen at about half the prior height.
  - Interpretation: shortening the forced-FLI window proportionally shortened the artifact. The failure is tied to the active `$D011` forcing region rather than a long-duration runaway.
  - Build note: no `$D018` switching; bottom marker moved up to match the short window.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel32_d011_early_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel32_d011_early_probe.prg`
  - USB test file: `afli_kernel32_d011_early_probe.prg`
  - Purpose: keep the same 32-line y-scroll sequence, but make the `$D011` store the first operation in the per-line loop.
  - Result: STABLE / BLACK RECTANGLE, NO BARS. Stable, but missing horizontal color bars. The blue border was interrupted by a wide black rectangle toward the top, with white/black vertical lines beneath the rectangle.
  - Interpretation: storing the next `$D011` value immediately after `$D012` changes is too early for the current line's badline latch. It removes the intended horizontal bars instead of fixing the rectangle.
  - Build note: no per-line border-color writes; the next `$D011` value is prepared during the rest of the scanline.
- Diagnostic:
  - Source: `src/c64/game/afli_kernel32_d011_latched_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_kernel32_d011_latched_probe.prg`
  - USB test file: `afli_kernel32_d011_latched_probe.prg`
  - Purpose: keep the current `$D011` value through the line-start latch, then write the next value later in the line.
  - Result: STABLE / MEDIUM BLACK RECTANGLE, NO BARS. Stable, but no horizontal color bands. User saw a medium horizontal black rectangle toward the top, a blue border interrupted by the black rectangle and below it, then white/black vertical lines of varied width.
  - Interpretation: the short post-latch delay still does not land in a correct FLI forcing window. Phase and write timing remain unresolved.
  - Build note: adds four `NOP`s after the `$D012` transition before preparing/storing the next `$D011` value.
- Diagnostic:
  - Source: `src/c64/game/afli_d011_phase_sweep_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_d011_phase_sweep_probe.prg`
  - USB test file: `afli_d011_phase_sweep_probe.prg`
  - Purpose: test all eight y-scroll phase offsets in one 64-line run, using 8-line phase bands and different border colors.
  - Result: STABLE / SMALL BLACK RECTANGLE. Stable; user saw horizontal rows of a few different colors on the left and right outside the center area, white/black vertical lines in the center, and a black rectangle about 3 rows high toward the top.
  - Interpretation: phase changes reduce the black artifact dramatically compared with the single-phase 32-line bar, but the compact packed sweep does not identify the best phase clearly enough.
  - Build note: uses the same pre-line write shape as the earlier phase probes, but changes the phase every 8 lines.
- Diagnostic:
  - Source: `src/c64/game/afli_d011_phase_blocks_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_d011_phase_blocks_probe.prg`
  - USB test file: `afli_d011_phase_blocks_probe.prg`
  - Purpose: repeat the eight phase offsets with four normal-display gap lines between phase bands.
  - Result: STABLE / FIVE SMALL BLACK BARS. Stable with five black horizontal bars; three were one row high and two were two rows high. Center stayed black/white vertical lines interrupted by the bars; outside color bands appeared toward the top with slight offsets; two small grey rectangles were visible in the upper half.
  - Interpretation: separated phase bands keep the artifact small, but the marker layout still does not identify the specific phase rows cleanly enough.
  - Build note: total active diagnostic window is 92 lines: eight 8-line phase bands plus seven 4-line gaps.
- Diagnostic:
  - Source: `src/c64/game/afli_d011_phase_color_rows_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_d011_phase_color_rows_probe.prg`
  - USB test file: `afli_d011_phase_color_rows_probe.prg`
  - Purpose: align the eight phase tests to alternating character rows and color those bitmap attribute rows directly.
  - Result: STABLE / MANY ONE-ROW BLACK BARS. Stable with several one-row black horizontal bars across the middle. The middle had colored rows and some white. Left/right horizontal color bands had slight rapid one-pixel edge shifts.
  - Interpretation: phase tests remain stable and small-artifact, but loop-counter phase mapping is still not clean. Derive y-scroll directly from `$D012` next.
  - Build note: starts at raster 58 with 8 forced-FLI lines and 8 normal-display gap lines per phase, so phase rows should be easier to read.
- Diagnostic:
  - Source: `src/c64/game/afli_d011_d012sync_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_d011_d012sync_probe.prg`
  - USB test file: `afli_d011_d012sync_probe.prg`
  - Purpose: use `$D012 & 7` directly instead of a loop-counter phase for each forced-FLI line.
  - Result: STABLE / MATCHES VICE. The hardware screen matched the VICE capture. The analyzer description was accurate: blue border/background, colored AFLI-like bands/blocks, persistent black vertical bar structure, and no recurrence of the same wide black rectangle from the calibrated D011-only failure.
  - Build note: 80-line window starting near raster 58; no `$D018` switching yet.
- Diagnostic:
  - Source: `src/c64/game/afli_d011_d012sync_d018_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_d011_d012sync_d018_probe.prg`
  - USB test file: `afli_d011_d012sync_d018_probe.prg`
  - Purpose: combine D012-derived `$D011` y-scroll timing with the known-stable compact `$D018` page switching.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_d011_d012sync_d018_probe_20m.png` retained 14 colors, useful AFLI-like bands/blocks, stable vertical bar structure, and no recurrence of the calibrated wide black rectangle.
  - Hardware result: STABLE / MATCHES VICE. User reported the real C64U screen was identical to the VICE window.
  - Interpretation: continue compact-kernel work from this combined baseline. The decision rule does not require porting a known-good PAL FLI/AFLI kernel yet.
- Diagnostic:
  - Source: `src/c64/game/afli_8bank_stripe_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_8bank_stripe_probe.prg`
  - USB test file: `afli_8bank_stripe_probe.prg`
  - Purpose: keep the hardware-confirmed compact D012-derived `$D011` plus `$D018` kernel baseline while making the eight AFLI screen RAM banks prove deliberate per-8x1 strip color changes more clearly.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_8bank_stripe_probe_20m.png` retained 14 colors, low black coverage (`2.3974%`), no likely shifted bands, and no calibrated wide black rectangle. The main full-width horizontal regions were the normal top/bottom border/background areas and a thin top marker band, not repeated full-width AFLI-window bars.
  - Diff result: changed `95.6572%` of pixels versus the calibrated D011-only failure, `48.7171%` versus the previous combined D012/D018 baseline, and `66.2042%` versus the D018-only control, with differences concentrated in the display area for the latter two comparisons.
  - Hardware result: STABLE / MATCHES VICE. User compared the real C64U screen with the VICE window and reported the hardware result looked identical.
  - Interpretation: the compact 8-screen-bank stripe path passes Gate 2's current AFLI color-change criterion. Continue compact-kernel tuning from `src/c64/game/afli_8bank_stripe_probe.c`; next useful compact step is a left-edge FLI-bug characterization probe.
- Diagnostic:
  - Source: `src/c64/game/afli_left_edge_probe.c`
  - Baseline source copied from: `src/c64/game/afli_8bank_stripe_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_left_edge_probe.prg`
  - USB test file: `afli_left_edge_probe.prg`
  - Purpose: characterize the predictable left-edge FLI bug/artifact zone using the hardware-matched compact D012-derived `$D011` plus `$D018` 8-bank stripe kernel. The probe kept the same 80-line kernel and analyzer workflow, but changed the synthetic bitmap/screen-page content to include narrow vertical reference markers across the leftmost 0-40 pixels and several known-safe markers to the right.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_left_edge_probe_20m.png` retained 14 colors, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Black coverage increased to `12.3526%` because the probe intentionally adds black-backed reference markers.
  - Diff result: changed `39.1774%` of pixels versus the hardware-matched `afli_8bank_stripe_probe_20m.png`, with the diff bounded to display content area `[32, 35, 351, 234]`; changed `89.9414%` versus the calibrated D011-only failure.
  - Hardware result: STABLE / MATCHES VICE. User compared the real C64U screen with the open VICE window and reported it was identical.
  - Interpretation: the compact kernel keeps left-edge artifacts local/stable enough for the next Gate 2 step. This became the baseline for the hardware-sprite overlay probe. Do not generate SVG mockups and do not make more fixed phase-sweep variants unless a specific new timing question requires it.
- Diagnostic:
  - Source: `src/c64/game/afli_sprite_overlay_probe.c`
  - Baseline source copied from: `src/c64/game/afli_left_edge_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_sprite_overlay_probe.prg`
  - USB test file: `afli_sprite_overlay_probe.prg`
  - Purpose: prove that simple hardware sprites remain visible and stable over the current hardware-matched compact AFLI content baseline, without introducing a sprite multiplexer or changing the AFLI kernel.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_sprite_overlay_probe_20m.png` retained 15 colors, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Black coverage was `12.6857%`, close to the left-edge baseline. The diff versus `build/vice_shots/afli_left_edge_probe_20m.png` changed `4.8981%` of pixels and was bounded to `[104, 75, 263, 210]`, matching the sprite overlay area.
  - Diff result: changed `89.4857%` of pixels versus the calibrated `afli_kernel80_d011_only_probe_10m.png` failure baseline.
  - Hardware result: STABLE / MATCHES VICE. User compared the real C64U screen with the open VICE window and reported it was identical.
  - Interpretation: hardware sprites are viable over the compact AFLI display baseline. The next useful sprite diagnostic is a static gameplay-layout probe with representative golfer/ball/flag/cursor sprite positions before testing animation, sprite phase transitions, or multiplexing.
- Diagnostic:
  - Source: `src/c64/game/afli_gameplay_sprite_layout_probe.c`
  - Baseline source copied from: `src/c64/game/afli_sprite_overlay_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_gameplay_sprite_layout_probe.prg`
  - USB test file: `afli_gameplay_sprite_layout_probe.prg`
  - Purpose: replace the two diagnostic sprites with the representative static gameplay sprite budget: six placeholder golfer sprites, one ball sprite, and one flag/cursor sprite, while keeping the same compact AFLI kernel, left-edge marker content, and valid sprite pointers across all eight AFLI screen RAM pages.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_gameplay_sprite_layout_probe_20m.png` retained 15 colors, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Black coverage was `11.2534%`, lower than the prior sprite-overlay baseline. The diff versus `build/vice_shots/afli_sprite_overlay_probe_20m.png` changed `6.9259%` of pixels and was bounded to `[99, 75, 291, 210]`, matching the gameplay sprite layout area.
  - Diff result: changed `90.5168%` of pixels versus the calibrated `afli_kernel80_d011_only_probe_10m.png` failure baseline.
  - Hardware result: STABLE / MATCHES VICE. User compared the real C64U screen with the open VICE window and reported it was identical.
  - Interpretation: the static representative gameplay sprite budget is stable over the compact AFLI display baseline. Proceed to a sprite phase-transition probe next; do not add animation, multiplexing, or REU restore logic until that transition path is isolated.
- Diagnostic:
  - Source: `src/c64/game/afli_sprite_phase_transition_probe.c`
  - Baseline source copied from: `src/c64/game/afli_gameplay_sprite_layout_probe.c`
  - Build command includes: `-dNUM_IRQS=4`
  - Build output: `build/afli_sprite_phase_transition_probe.prg`
  - USB test file: `afli_sprite_phase_transition_probe.prg`
  - Purpose: keep the compact AFLI kernel, left-edge marker content, and eight-page sprite pointer setup while changing only static sprite enable/layout states between representative gameplay phases: aiming, swing pre-contact, swing post-contact, and ball flight.
  - VICE/analyzer result: PASS. The 20M-cycle capture at `build/vice_shots/afli_sprite_phase_transition_probe_20m.png` retained 15 colors, reported no likely shifted bands, and did not reproduce the calibrated wide black rectangle. Black coverage was `11.5598%`. The diff versus `build/vice_shots/afli_gameplay_sprite_layout_probe_20m.png` changed `2.4921%` of pixels and was bounded to `[99, 45, 218, 174]`, matching the sprite state transition area.
  - Diff result: changed `90.7341%` of pixels versus the calibrated `afli_kernel80_d011_only_probe_10m.png` failure baseline.
  - Hardware result: STABLE / MATCHES VICE. User compared the real C64U screen with the open VICE window and reported it was identical.
  - Interpretation: static gameplay sprite phase transitions are stable over the compact AFLI display baseline. Proceed to simple sprite animation timing next; defer sprite multiplexing and REU-backed bake/restore until the animation timing path is isolated.
- Gate 0A analyzer batch:
  - `afli_kernel80_d011_only_probe.prg` — calibrated failure baseline.
  - `afli_kernel80_d011_const_probe.prg` — repeated constant `$D011=$3B` control.
  - `afli_kernel80_d018_only_probe.prg` — compact `$D018`-only control.
  - `afli_d011_phase_sweep_probe.prg` — packed phase sweep.
  - `afli_d011_phase_blocks_probe.prg` — separated phase bands.
  - `afli_d011_phase_color_rows_probe.prg` — colored row phase diagnostic.
  - `afli_d011_d012sync_probe.prg` — current hardware-matching D012-derived y-scroll diagnostic.
  - Compare palette, solid-region bounds, horizontal/vertical bars, likely shifted bands, and screenshot diffs from the calibrated failure baseline. Do not rerun all older standard-hires or split-slot probes unless a specific question needs that evidence.

## REU Lessons

What is proven locally:

- `reu_test.prg` passed on hardware.
- `c64uos-simplified` provides Oscar64/no-GEOS prior art for direct `$DF00-$DF0A` REU access.
- ReadyOS provides large-scale cc65 prior art for treating REU as a 16MB banked working store.
- `afli_reu_bake_restore_probe.prg` passed as a tiny REU-backed AFLI bitmap bake/restore proof over the hardware-matched compact AFLI + gameplay sprite baseline. VICE with `-reu -reusize 16384` matched the C64U hardware run for this small bitmap-cell restore.
- `afli_reu_color_byte_restore_probe.prg` passed as a one-cell staged AFLI screen-page/color-byte restore proof. The safe staged path copied live screen-page bytes to ordinary RAM at `$3000`, STASHed/FETCHed that contiguous 8-byte staging buffer through REU, and CPU-copied bytes back to live screen pages. VICE matched real C64U hardware.
- `afli_reu_color_row_restore_probe.prg` passed as a four-cell staged AFLI screen-page/color-byte restore proof. The safe staged path copied row 6, cols 28-31 from all eight live screen pages to ordinary RAM at `$3000`, STASHed/FETCHed that contiguous 32-byte staging buffer through REU, and CPU-copied bytes back to live screen pages. VICE matched real C64U hardware.
- `afli_reu_color_8cell_row_restore_probe.prg` passed as an eight-cell staged AFLI screen-page/color-byte restore proof. The safe staged path copied row 6, cols 28-35 from all eight live screen pages to ordinary RAM at `$3000`, STASHed/FETCHed that contiguous 64-byte staging buffer through REU, and CPU-copied bytes back to live screen pages. VICE matched real C64U hardware.
- `afli_reu_color_4x2_restore_probe.prg` passed as a 4x2-cell staged AFLI screen-page/color-byte restore proof. The safe staged path copied row 6, cols 28-31 across two visible rows from all eight live screen pages to ordinary RAM at `$3000`, STASHed/FETCHed that contiguous 64-byte staging buffer through REU, and CPU-copied bytes back to live screen pages. VICE matched real C64U hardware.
- `afli_reu_4x2_bitmap_color_restore_probe.prg` passed in VICE as a combined 4x2 bitmap plus staged AFLI screen-page/color-byte restore proof. It keeps the color staging buffer at `$3000`, adds a separate bitmap staging buffer at `$3100`, STASHes/FETCHes only ordinary RAM staging buffers through REU, and CPU-copies restored bytes back to live AFLI bitmap/screen-page memory. The user inspected the visible VICE run and reported it looked correct. Treat same-pattern staged scaling as VICE-predictive unless a later probe changes the hardware interaction model.
- `afli_reu_4x2_bitmap_color_simple_probe.prg` passed in VICE as the simplified visual version of the combined staged restore proof. It keeps the same compact kernel, same 4x2 geometry, and same separated staging buffers, but disables sprites and replaces the busy stress screen with a much quieter temporary-marker versus restored-target diagnostic. Analyzer reported 15 colors, no likely shifted bands, no calibrated wide black rectangle, and a repeat 20M capture diff of `0.0%`. Live VICE showed slight top flicker and a stable offset in a grey guide column; both are outside the restore target and are treated as benign but visually distracting.
- `afli_reu_4x2_bitmap_color_cleanup_probe.prg` was stable in VICE but did not complete the visual cleanup. It reduced the palette to 6 colors and preserved `0.0%` repeat-capture stability with no likely shifted bands and no calibrated wide black rectangle, but two persistent light-grey vertical regions remained. Treat this as evidence that the remaining grey columns need an AFLI-column/edge isolation diagnostic before staged restore scaling.

What remains to prove:

- Golf-specific direct REU helper using the simplified Oscar64 pattern.
- Round trips across banks `0`, `1`, `15`, and `255`.
- Transfer sizes `256B`, `1KB`, `9KB`, `16KB`, and `$B600`.
- Isolate the remaining light-grey AFLI columns before scaling staged restore regions. The first cleanup probe was stable but still showed persistent grey regions at approximately `x=32..55` and `x=104..119`; determine whether these come from compact AFLI/FLI edge exposure, screen-page tail/pointer exposure, or another page-boundary artifact. Direct STASH from live AFLI screen-page bytes caused a VICE drop to BASIC during bracketing and should remain avoided.
- Complete AFLI-region restore after the combined small-rectangle path is isolated.

## Turbo Lessons

What is proven:

- Software writes to `$D031` work when the C64U menu is set to `U64 Turbo Registers`.
- A simple text-mode probe measured about `13x-14x` speedup on the tested hardware/settings.
- The standard-hires polygon budget probe measured terrain-like Oscar64 bitmap fills at `13/25/45/85` frames for 10/25/50/100 polygons at 1MHz, and `0/0/1/1` frames with `$D031=15` turbo.

What remains to investigate:

- Why the measured speedup is `13x-14x` rather than closer to `48x`.
- Whether the probe is frame-bound, memory-bound, or still affected by VIC/memory arbitration.
- Whether disabling badline timing during hidden render phases improves compute throughput.
- Whether a pure timer-free "work until raster edge" benchmark is enough, or if we need a different measurement method.

Design implication:

- Treat turbo as validated but measured, not magic. For standard-hires polygon ground rendering, 50-100 polygons are now practical as a near-term visual-probe budget. A later profiler can split `$D031=15` from `$D031=$8f` to compare compatible turbo against turbo with badlines disabled during hidden redraws.

## Video Standard Lessons

Current policy:

- NTSC is the primary user-facing target for v1. Do not require users to switch the C64U to PAL unless a future PAL-only feature is deliberately accepted.
- The standard-hires ground renderer should be compatible with both NTSC and PAL because it is not raster-timed. It draws into a bitmap and then displays the result.
- Existing polygon timing probes converted CIA ticks into frame estimates with a PAL-oriented divisor. Treat those frame counts as historical labels, not as a PAL display-mode decision.
- Future timing probes should report raw CIA ticks and elapsed milliseconds/seconds, then optionally show PAL and NTSC frame estimates separately.
- Gameplay animation, swing timing, ball flight, cursor blink, and music tempo should use elapsed time or per-standard constants rather than assuming one video frame rate.
- Raster-timed features such as AFLI, split-screen sky/horizon bands, stable raster IRQs, and badline-sensitive display tricks require separate PAL and NTSC validation before becoming gameplay dependencies.

## Current Feasibility Summary

The architecture is still feasible, but the gameplay display direction is shifting:

- REU use is strongly supported.
- Hires bitmap drawing is supported.
- Software turbo is supported with the correct menu setting.
- 3D line projection is supported.
- Filled projected polygon rendering is supported.
- Terrain-shaped projection, painter sorting, and camera/view setup are hardware-supported in standard hires diagnostic mode.
- AFLI is still the riskiest graphics layer. It is no longer blocked at the original flashing-raster failure, but the stable cleanup probe still showed persistent light-grey vertical regions.
- The current AFLI staged REU restore functional baseline remains `afli_reu_4x2_bitmap_color_simple_probe.prg`: compact D012-derived `$D011` plus `$D018` kernel, valid sprite pointers across all eight AFLI screen RAM pages with sprites disabled, separated 4x2 screen-page/color staging at `$3000`, separated 4x2 bitmap staging at `$3100`, and a simplified temporary-marker versus restored-target presentation.
- VICE remains viable for same-pattern staged REU restore checks after repeated hardware comparisons, but staged restore scaling should wait until the grey-column source is isolated. `afli_reu_4x2_bitmap_color_cleanup_probe.prg` proved repeat-stable but did not remove the remaining light-grey vertical regions. Hardware retest is optional until a probe changes a significant hardware interaction factor: direct live-memory REU STASH, substantially different transfer size/page or bank crossing, new AFLI kernel timing, turbo/display interaction, sprite multiplexing, full-region restore, or bitmap stamp/tree integration. Do not STASH directly from live AFLI screen pages, and do not add sprite multiplexing, full-region restore, bitmap stamps, or tree logic yet. Port a known-good PAL FLI/AFLI kernel only if a later compact step reintroduces the wide rectangle, collapses to monochrome, or grows repeated full-width bars.
- For gameplay, the near-term plan is to pause AFLI scaling and continue proving a safer standard-hires ground path. `polygon_budget_turbo_probe.prg` passed on real C64U hardware and showed 50-100 terrain-like standard-hires polygons are practical with `$D031=15`; `standard_hires_course_model_probe.prg` also passed as a richer standard-hires-only visual model with a curved fairway ribbon, green, bunkers, water/rough shapes, and fill patterns. `multi_hole_standard_hires_probe.prg` passed on real C64U hardware with all four key-cycled standard-hires hole variants visible. `standard_hires_detail_timing_probe.prg` passed on hardware: heavier 50/75/100 polygon scenes measured `66/98/130` frames at 1MHz and `1/2/2` frames with `$D031=15` turbo, and the raw keyboard-matrix polling rebuild cycled its visual scenes after the results table. `standard_hires_perspective_refinement_probe.prg` appeared to work on hardware, then was updated to lower the horizon slightly and reserve more vertical room for sky/horizon art. `standard_hires_golfer_scale_probe.prg` has now been built to overlay a simple three-sprite golfer footprint on those camera tunings, but golfer implementation is paused after static sprite-editor work. `generated_hole_standard_hires_probe.prg`, a standard-hires-only PRG built from one course-model editor draw list with a `100 / 200 / 300` polygon detail ladder, raw CIA ticks, NTSC elapsed milliseconds/seconds, and separate PAL/NTSC frame estimates, worked on real C64U hardware; timing values still need to be recorded. Do not introduce REU, AFLI, split-screen, tree stamps, or golfer animation in this phase.
