# VICE Screenshot Analyzer

Host-side PNG analyzer for Gate 0A AFLI/raster diagnostics. It reads VICE screenshots, scans exact RGB pixels from top-left to bottom-right, stores reconstructable per-row color runs, and reports measurable features instead of relying on retired SVG mockups.

## Usage

Use the bundled workspace Python on this machine:

```powershell
& 'C:\Users\marco\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe' `
  src\tools\vice_screenshot_analyzer\analyze_vice_png.py `
  build\vice_shots\afli_kernel80_d011_only_probe_10m.png `
  --validate-calibrated `
  --json-out build\vice_shots\afli_kernel80_d011_only_probe_10m.analysis.json `
  --all-row-runs
```

Capture a VICE screenshot from a built PRG:

```powershell
& '.tools\vice\GTK3VICE-3.10-win64\bin\x64sc.exe' `
  -default -sounddev dummy -warp -limitcycles 20000000 `
  -exitscreenshot 'build\vice_shots\afli_d011_d012sync_probe.png' `
  'build\afli_d011_d012sync_probe.prg'
```

Compare two screenshots:

```powershell
& 'C:\Users\marco\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe' `
  src\tools\vice_screenshot_analyzer\analyze_vice_png.py `
  build\vice_shots\afli_d011_d012sync_probe.png `
  --diff build\vice_shots\afli_kernel80_d011_only_probe_10m.png build\vice_shots\afli_d011_d012sync_probe.png `
  --json-out build\vice_shots\afli_d011_d012sync_probe.analysis.json `
  --all-row-runs
```

## Report Contents

- Image size and pixel count.
- Exact RGB palette with counts, percentages, and color bounding boxes.
- Per-row RGB runs in scan order. With `--all-row-runs`, the JSON contains every row run, so the full image can be reconstructed from the report.
- Connected solid-region bounding boxes.
- Horizontal and vertical bar candidates.
- Likely adjacent-row shifted bands.
- Screenshot-to-screenshot diffs: changed pixel count, diff bounds, connected diff regions, and top color transitions.

## Calibrated Fixture

The useful calibrated fixture is:

```text
build/vice_shots/afli_kernel80_d011_only_probe_10m.png
```

The shorter `afli_kernel80_d011_only_probe.png` capture is currently all black and should not be used as the visual baseline.
