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
- centerline stations include fairway width samples
- centerline station elevations can be edited with sliders or number fields
- quick elevation presets create flat, uphill, valley, or rolling profiles
- green and hazards are simple ellipses or polygons
- green and hazard elevations are synced from the current centerline elevation
  profile while preserving their initial offsets
- terrain output includes rough/base, fairway, green, water, bunker, and
  optional rough islands
- budget buttons generate 50, 75, 100, 200, and 300 polygon target versions
- 200/300 targets add dense fairway detail and rough contour polygons for
  hardware redraw probes; they are not the intended default gameplay budget yet
- C64 perspective preview uses the same style of lower-horizon standard-hires
  camera formula from the current C probes
- export includes debug JSON and Oscar64-friendly C arrays using signed 12.4
  fixed-point yard coordinates

Elevation is still intentionally simple 2.5D terrain. The fairway ribbon
interpolates elevation between centerline stations; generated polygons carry
per-vertex `elev` values for the C64 probe. This is enough to test hills,
downhill approaches, raised greens, and carry hazards before adding a fuller
terrain mesh or green micro-slope model.

The next validation step is to feed one exported draw list into a
standard-hires-only C64 probe and render it with the existing turbo-wrapped
polygon path. Keep that probe within the current phase constraints: no AFLI, no
REU, no split-screen, no tree stamps, and no golfer animation.
