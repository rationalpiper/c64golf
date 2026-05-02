# Course Model Editor

Standalone browser preview/generator for the first C64 Golf 2.5D course model
pipeline.

Open `index.html` directly in a browser. No build step or server is required.

This is intentionally a preview/generator, not a full editor. It loads four
hardcoded hole models and turns compact yard-based design data into
standard-hires-friendly polygons.

Use `Generate Random` to append a new sample hole to the selector. The random
generator stays inside conservative golf-course limits: par 3/4/5 length bands,
bounded doglegs, 4-6 centerline stations, modest elevation profiles, green
sizes in a playable range, and a small set of water, bunker, and rough hazards.

- `x`: lateral left/right in yards
- `z`: distance down the hole in yards
- `elev`: height in yards
- centerline stations include fairway width samples plus optional lateral
  terrain shape: `crossSlope`, `crown`, and `bowl`
- centerline station elevations can be edited with sliders or number fields
- quick elevation presets create flat, uphill, valley, or rolling profiles
- lateral shape presets create flat, crowned, bowl-shaped, or mixed tee-shot
  curvature profiles
- green and hazards are simple ellipses or polygons
- green and hazard elevations are synced from the current centerline elevation
  profile while preserving their initial offsets
- terrain output includes rough/base, fairway, green, water, bunker, and
  optional rough islands
- water and bunker hazards are currently drawn as simple geometry while texture
  and tone refinement is paused
- budget buttons generate 50, 75, 100, 200, 300, 450, and 600 polygon target
  versions
- 300/450/600 targets add dense adjacent fairway mesh cells for hardware redraw
  probes; they are geometry-evaluation budgets, not final gameplay art targets
- the C64 preview/export path now separates model resolution from draw
  resolution: it keeps the dense fairway model, then builds a projected
  screen-error draw list that merges subpixel far bands and skips collapsed
  quads before writing the compact C arrays
- C64 perspective preview uses the same style of lower-horizon standard-hires
  composition from the current C probes, but now projects through a real
  pinhole camera with camera height, downward pitch, view-space depth, and
  perspective divide
- C64 perspective preview now emphasizes geometry over texture while the ground
  shape is being evaluated
- export includes debug JSON and Oscar64-friendly C arrays using signed 12.4
  fixed-point yard coordinates
- `export_c64_probe_arrays.js` regenerates the compact projected quad arrays
  embedded by the standard-hires generated-hole PRGs

Elevation is still intentionally simple 2.5D terrain. The fairway ribbon
interpolates center elevation, lateral tilt, crown, bowl, and width between
centerline stations; generated polygons carry per-vertex `elev` values for the
C64 probe. This is enough to test hills, cross-slopes, crowned landing zones,
low collection areas, raised shoulders, shaped aprons, and carry hazards before
adding a fuller terrain mesh or green micro-slope model.

The next validation step is to feed one exported draw list into a
standard-hires-only C64 probe and render it with the existing turbo-wrapped
polygon path. Keep that probe within the current phase constraints: no AFLI, no
REU, no split-screen, no tree stamps, and no golfer animation.

Current visual direction: texture, dither, and tone-overlay refinement is
eliminated from the active shape pass. Fairways are generated as an adjacent
polygon mesh, with lateral curvature communicated through projected geometry
first.
Use wireframe/debug polygon overlays when judging the shape pass; filled and
tone-only views are secondary until the fairway, apron, hazards, and contour
polygons have convincing silhouettes under foreshortening.
