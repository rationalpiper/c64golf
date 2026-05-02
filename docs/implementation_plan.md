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

**Current generated-hole hardware probe result:** PASS. `src/c64/game/generated_hole_standard_hires_probe.c` is the first C64 PRG built from the course-model pipeline's dogleg-left draw list. To preserve the existing `$4000` screen / `$6000` bitmap layout, the source export is projected into a compact 300-record standard-hires quad list before embedding; the PRG still renders real course-model polygons rather than synthetic benchmark quads. It stays standard-hires only, uses the existing `$D031=15` turbo-wrapped bitmap polygon path, reports raw CIA ticks plus NTSC elapsed milliseconds/seconds and separate PAL/NTSC frame estimates, and uses raw keyboard-matrix polling after timing. A hardware hang in the first live-table build isolated an important data-shape hazard: some projected quads collapse to zero height near the horizon, and Oscar64's `bm_polygon_fill()` can hang on those degenerate records. The probe now skips collapsed/offscreen records before calling the filler, without changing generator logic.

**Recorded generated-hole hardware timing:** PASS. Real C64U hardware recorded normal `N` and turbo `T` rows for 100/200/300 generated-course polygon fills:

```text
MODE  POLYS  TICKS    MS    SEC  PAL  NTSC
N     100    1599097  1564  1    81   94
N     200    2937856  2873  2    149  172
N     300    4218058  4124  4    215  247
T     100    25248    25    0    1    1
T     200    46733    46    0    2    3
T     300    66705    65    0    3    4
```

**Budget decision:** use 300 polygons as the proven rich once-per-shot redraw baseline, and begin testing denser 450/600-polygon mesh exports now that hardware showed 300 polygons at about `65 ms`, or roughly `4` NTSC frames, with `$D031=15`. Preserve the current constraints: no AFLI, no REU, no split-screen, no tree stamps, and no golfer animation. Extra polygons must be semantically useful: better fairway silhouette, width changes, landing-zone crown/bowl shape, green/apron shaping, deliberate hazard edges, dogleg-side rough, and yard-based camera presets per hole. Also add generator/export validation to avoid collapsed projected quads before they reach Oscar64's polygon filler.

**Current visual-quality decision:** pause texture and dither refinement until the generated ground shape reads better. The `TEESHOT.PRG` texture experiments showed that repeating patterns, random dark pixels, and early water/bunker color gradations do not solve the main problem when the underlying fairway/ground silhouette is still weak. The next quality pass should prioritize form before surface treatment:

- replace the course-model editor's pseudo-perspective projection with a real pinhole camera model: world `x/elev/z` points, camera height, downward pitch, view-space transform, and perspective divide
- use wireframe/debug polygon overlays first when evaluating generated shapes, because filled/tone polygons can hide whether the underlying fairway, apron, hazard, and contour shapes are correct
- temporarily eliminate texture, dither, and tone-overlay polygons while validating shape; the tee-shot debug view should start as an adjacent fairway mesh plus simple green/hazard outlines, and C64 debug builds should render geometry-only wireframe
- improve tee-shot fairway silhouette and width changes
- add lateral curvature/cross-slope so terrain can tilt and crown across the hole, not only rise/fall from tee to green
- decimate or merge far mesh geometry based on projected screen size, because distant polygons can collapse into the same 1-2 hires rows and become a solid wireframe band
- after the mesh reads correctly, consider broad contour/tone bands generated from ground shape, not random texture
- improve green, apron, bunker, and water placement as course architecture
- keep fairway largely flat green until the shape itself is convincing
- resume texture/dither work only after the ground model can communicate slopes, lips, carries, and landing areas through geometry and large tone regions

**Standard-hires edge and texture rules:** final gameplay rendering should not show generated polygon boundaries just because they exist. Treat polygons as construction geometry; draw visible lines only when they communicate a golf feature. Debug builds may include a mesh/wireframe overlay, but final builds should use terrain fills, subtle texture masks, and semantic feature edges. Preserve some of Leaderboard's clean flat-graphic character: textures should be selective and sparing rather than applied uniformly across the whole course.

**Screen-error draw-list rule:** keep the course model dense enough for shape, slope, collision, and alternate camera exports, but do not draw every model polygon when the camera projection makes them indistinguishable. The tee-shot export should be screen-error driven:

- near camera: draw detailed mesh cells, because projected height/width leaves visible space between wireframe lines
- mid distance: merge or skip some internal mesh edges when projected polygon height falls below a few pixels
- far/horizon: draw only semantic silhouettes and readable feature outlines, such as fairway boundary, green, bunker/water edge, or landing-area contour
- debug wireframe: suppress internal mesh lines when adjacent projected edges land on the same or neighboring screen rows
- filled render: merge far fairway strips into broader solid polygons instead of layering many subpixel-height quads

Initial practical thresholds: if projected polygon height is below about `2 px`, do not draw its internal wireframe; if a projected band is below about `4 px`, merge several longitudinal strips into one draw polygon; near the horizon, prefer feature silhouettes over dense mesh. This keeps far geometry from clumping into a white band in standard hires while preserving a dense underlying model for future views.

**Projection correction:** the editor/export must not rely on `screenY = horizon + depth / z` as the course camera. That reciprocal-distance shortcut compresses far `z` values but does not model a tilted camera looking at a 3D ground plane, so curvature and tone bands collapse into flat horizontal strips. Use a real camera transform for both host preview and exported C64 quad coordinates: subtract camera position, rotate by camera pitch/yaw as needed, then project with `screenX = cx + focal * viewX / viewZ` and `screenY = cy - focal * viewY / viewZ`. Foreshortening should emerge from per-vertex `viewZ`; the near and far edges of the same polygon must project with different depth.

| Element | Near / foreground | Mid distance | Far / horizon |
|---|---|---|---|
| Fairway | mostly flat; optional subtle mow/dither texture only when close | usually flat; texture only if it clarifies slope/lighting | solid fill |
| Rough | modest darker/noisier texture only near camera or important boundaries | sparse or flat rough tone | solid darker band or merged contour |
| Green | smooth green fill plus thin semantic edge/lip if useful | thin edge only when it reads clearly | no edge or simple small shape |
| Bunker | visible lip/edge plus sand dots or hatch | simplified lip and lighter sand fill | solid light shape or omitted lip |
| Water | shoreline edge plus horizontal shimmer texture | shoreline plus sparse shimmer | solid/dark band, no fine shimmer |
| Tee/path | hard edge only near camera | simplified | hidden or merged |

Distance detail should generally decrease toward the horizon. The far scene must not accumulate wireframe clutter from compressed polygon edges. Use projected screen position/height as a practical distance proxy: lower screen may get detailed mesh or later subtle texture, middle screen usually simplifies to coarser mesh and flat fills, and upper/horizon screen suppresses internal mesh, texture, and outlines unless a hazard or green needs to remain readable.

Use darker/lighter texture colors primarily as lighting/elevation cues, not as decoration. Subtle foreground texture can help the near ground feel tactile, but the bigger role for alternate tones is to model slope, contour, bunker lips, raised greens, shaded rough, and chipping/putting areas around the green. Around-green views may justify more localized texture detail than tee/fairway views because the player needs to read surface change more precisely.

**Distance-banded fairway texture rule:** the main fairway should usually read as flat green, closer to Leaderboard and the console golf reference than to a noisy tiled texture. Use visible dither mostly in the foreground and reduce it with distance. The renderer/generator should support horizontal or projected fairway bands with different tone/pattern choices as distance changes:

- foreground/lower screen: darker green sparse/checker dither or grass speckle for tactile close ground
- near-mid: softer, more organized sparse dither
- mid fairway: mostly flat green with broad tone polygons
- far fairway/horizon: flat or merged solid fills with little or no grass texture

These bands can do double duty as distance cues and lighting/elevation cues. They should generally follow projected course strips or fairway contour bands rather than arbitrary screen rectangles. Extra dither should not be applied uniformly across the fairway; it should appear where the player is close to the surface, where slope/lighting needs emphasis, or around green/chipping/putting areas.

**Elevation-driven random dither rule:** implement grass darkening as deterministic generated noise, not hand-tiled texture. For each grass polygon or overlay area, the generator/renderer derives a dark-pixel probability from elevation, distance, and band transitions:

- Higher areas have zero or near-zero dark dither probability, so raised/sunlit fairway and green surfaces remain clean.
- Lower areas within an elevation-changing hole get progressively more dark dither probability, with rough allowed a higher maximum than fairway or green.
- Dither fades down with distance: foreground and around-green views may show visible speckling, mid fairway should be subtle, and far fairway should usually be flat.
- Fairway strip boundaries or tee-box/collar transitions can add a narrow high-probability dark band, especially where adjacent strips change elevation.
- The random source must be seeded from stable hole/polygon/screen or world coordinates so the same hole always draws the same pixels.

The first host-preview implementation lives in `src/tools/course_model_editor/index.html`: grass surfaces are filled normally, then sparse dark pixels are clipped into the polygon. Probability is highest for lower foreground grass and for narrow elevation-transition bands, while the highest terrain in the hole receives no dark dither. Debug JSON now includes per-polygon dither metadata; the Oscar64 C array export still omits it until the C64-side representation is chosen. Later C64 export can either emit pattern/density metadata or precomputed dither masks.

**Lighting and shadow rule:** choose one consistent v1 sun direction and let it drive subtle dither/highlight decisions. Start with a high upper-left/front-left sun relative to the camera unless a later course-camera test proves another direction reads better. Darker green or grey-green dither should mean shade, lower terrain, or reduced sun exposure; lighter dither/highlight should mean raised or sun-facing terrain. This keeps texture meaningful instead of decorative.

- Fairways: mostly flat green, with darker dither only for lower/shaded contour areas or close foreground texture.
- Greens and surrounds: use subtle light/dark patches to clarify crowns, slopes, collection areas, and chipping/putting surface changes.
- Bunkers and water: dark earth/lip polygons on the camera-far or shadow side, lighter edge or fill on the sun side when it improves readability.
- Tree shadows: when introduced, draw long soft dithered dark shapes projected away from the sun direction, especially across fairway/rough foreground areas.
- Generator implication: elevation and object placement should eventually output enough lighting metadata, or enough surface orientation/elevation context, for the renderer to choose shadow/highlight pattern variants consistently.

**Proposed v1 terrain color/dither system:** use a small semantic palette of terrain tones rather than arbitrary texture choices. Each rendered terrain polygon or overlay band should choose from these named treatments based on terrain type, distance, lighting/elevation, and feature role.

| Treatment | Standard-hires color pair | Pattern role | Intended use |
|---|---|---|---|
| `grass_flat` | green / green | solid | default fairway and calm mid-distance grass |
| `grass_sun` | light green / green | sparse or solid highlight | sun-facing fairway/green crowns, raised shoulders |
| `grass_foreground` | light green / green or green / dark grey | sparse speckle/checker | close tee/lie surface only |
| `grass_shadow` | dark grey / green | very sparse dark dither | lower fairway, shaded contour, tee collar, tree shadow edge |
| `rough_flat` | green / dark grey | solid or sparse | rough fields, darker side bands |
| `rough_clump` | green / dark grey | sparse clumps | foreground rough, rough/fairway transition, lie collar |
| `green_flat` | light green / green | solid | putting surface and close green |
| `green_slope` | green / light green or dark grey / green | sparse contour overlay | green crowns, bowls, collection areas |
| `sand_flat` | light grey / light grey | solid | current bunker body test: pale dry sand |
| `sand_lip` | brown / light grey | solid edge | current bunker lip test; deeper bunkers use a wider lip before the light-grey sand begins |
| `water_flat` | blue / blue | solid | calm water body |
| `water_shimmer` | light blue / blue or cyan / blue | horizontal sparse lines | near/mid water highlights only when the projected water area is large enough |
| `water_bank_shadow` | brown / blue, black / blue, or dark grey / blue | solid dark edge band | camera-far bank/drop where water is lower than grass, Leaderboard-style water lip |
| `path_dirt` | orange / brown | sparse or solid | cart path, dirt edge, bridge/feature detail |
| `deep_shadow` | black / dark grey or black / green | solid/sparse | rare strong shadow under golfer/objects or deep structure gaps |

Pattern density should be named and reused:

- `solid`: no visible texture, used for most fairway/green/water areas.
- `sparse`: a few pixels per 8x8 cell, used for subtle shade/elevation.
- `band`: directional row/diagonal emphasis, used for contour, tee collar, water bank, or slope.
- `clump`: irregular sparse pattern, used for rough/foreground grass only.
- `shimmer`: horizontal broken lines, used for water only.

Apply the system by camera role:

- Tee/fairway target surfaces: mostly `grass_flat`, with broad `grass_sun` or `grass_shadow` polygons for lighting/elevation.
- Foreground lie/tee box: may use `grass_foreground` plus a narrow `grass_shadow` or `rough_clump` collar to separate tee/lie from fairway.
- Rough: mostly `rough_flat`, with `rough_clump` only near camera or important boundaries.
- Green complex: `green_flat` with sparse `green_slope` overlays around crowns, bowls, apron, and chipping/putting surfaces.
- Water: distance-banded semantic layers. Far water should collapse to `water_flat` standard blue only. Mid water can add a brown/black/dark-grey `water_bank_shadow` on the side furthest from the golfer/camera. Near water can use all available water tones: dark earth lip, blue body, plus light-blue/cyan `water_shimmer` highlights.
- Bunkers: keep the first test simple. Use a brown `sand_lip` on the camera-far or shadow-side edge and a solid light-grey `sand_flat` body. Deeper bunkers should have a visibly wider brown lip before the light-grey sand begins. Avoid yellow/white sand mixes until this basic read is validated.

Do not dither high-contrast pairs unless the feature is intentionally harsh. Green/black and blue/black are reserved for rare deep shadows, not general grass/water darkening. Most "darker green" or "darker blue" should be represented with sparse dark-grey dither or a dark edge band, not a full noisy fill.

**Water and bunker gradation generator rule:** hazards should not be single flat blobs when testing visual color/tone choices. These are semantic shape polygons, not a return to random texture/dither. Detail must reduce with projected screen size so far hazards remain clean silhouettes.

- far water: main `water` polygon only, standard blue
- mid water: main `water` polygon plus camera-far `water_shadow` / bank-lip strip in brown, black, or dark grey
- near water: far-bank lip, blue body, and smaller `water_highlight` / shimmer polygons using light blue or cyan
- far bunker: main `bunker` polygon only, pale light-grey
- mid/near bunker: larger camera-far `bunker_lip` polygon drawn under the body so a brown rim remains visible
- deeper bunker: increase the offset/width of the brown lip before the light-grey sand polygon begins

The lip side should be chosen relative to the current camera/export view, not permanently baked into the hole model. For tee-shot views, the visible Leaderboard-like cue is usually the edge of the water or bunker furthest from the golfer. These tone polygons are intended for standard-hires color-gradation testing in the host preview first. The C export assigns terrain IDs `6-9` for these generated tone polygons, but the C64 probe renderer still needs an updated terrain-to-color/pattern table before those extra IDs can be used directly on hardware. Further hazard texture/gradation tuning is paused until the fairway and ground-shape pass is stronger.

**Current texture probe built:** `src/c64/game/standard_hires_texture_tiles_probe.c` builds `build/standard_hires_texture_tiles_probe.prg` and USB `TEXTILES.PRG`. It is a standard-hires-only texture candidate gallery with four key-cycled pages. Each page shows rows for fairway, rough, sand, and water, with five candidate 8x8 masks across each row. The pages vary foreground/background color relationships to test subtle texture, shade/elevation tones, foreground-local detail, and hazard/surface readability while preserving the current constraints: no AFLI, no REU, no split-screen, no tree stamps, no golfer animation, and no generator changes.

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

Current limitation: the first course-model editor only models elevation along the hole's centerline. Both left and right fairway vertices at a station receive the same elevation, so the model can show uphill/downhill progression but not true left-to-right tilt, crowned fairways, bowls, shoulders, or widthwise curvature.

Next elevation-quality step: add a lightweight lateral surface model to the same 2.5D pipeline, not a full terrain mesh. This is now the next generator task before further texture work. Each centerline station can carry optional widthwise parameters such as:

```json
{
  "z": 170,
  "x": -18,
  "elev": 5,
  "fairwayWidth": 38,
  "crossSlope": -0.05,
  "crown": 2.0,
  "bowl": 0.0
}
```

Projected vertex elevation can then be derived from centerline elevation plus lateral offset:

```text
vertexElev = centerElev
           + lateralOffset * crossSlope
           + crownOrBowlCurve(lateralOffset / halfWidth)
```

Use `crossSlope` for left/right tilt, `crown` for center-high fairways or raised shoulders, and `bowl` for collection areas or low centers. Interpolate these values between centerline stations just like `elev` and `fairwayWidth`. The renderer can use the resulting surface orientation/elevation to choose subtle darker/lighter dither and to place sparse curved contour overlays. This is especially important around greens, chipping areas, and putting-adjacent views where surface read matters more than decorative texture.

For the next implementation pass, curvature should be visible first as geometry and broad tone regions: raised tee edge, fairway shoulders, crowned landing zone, low collection area, and shaped green/apron complex. Pixel-level texture should remain disabled or minimal during this pass so test feedback focuses on the shape of the course.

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

Decision after hardware timings:

- `300` turbo timing is comfortably fast for a rich once-per-shot redraw: `66705` CIA ticks, about `65 ms`, roughly `3` PAL or `4` NTSC frames.
- Treat 300 polygons as the proven baseline, then test 450/600 generated mesh exports to find the practical geometry budget on VICE/hardware.
- Keep a lower-count fast-preview/interaction mode as an option later, but do not implement that split until the high-detail mesh proves what the rich view should contain.
- Refine generator quality before adding new systems: green/apron outlines, hazard contours, dogleg-side rough, per-hole camera presets, and validation that prevents collapsed projected polygons from reaching the C64 fill routine.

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
