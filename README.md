# C64 Golf

A Leaderboard-inspired golf game for the **C64 Ultimate**, designed around Ultimate 64-era capabilities: 16MB REU, 48MHz turbo CPU, multi-SID audio, HDMI output, and enough storage to treat rich course data as normal instead of impossible.

## What Makes This Different

The original Leaderboard (1986) was technically brilliant but severely constrained: a handful of polygons per hole, visible multi-second redraws, and sparse minimalist visuals because everything had to fit in 64KB at 1MHz. This project revisits that formula with the modern C64U constraints removed:

- **More polygons, fast redraws:** Ultimate 64 turbo makes higher-detail 3D course views plausible.
- **Rich sky panoramas:** AFLI panoramas live in REU and are fetched by facing direction.
- **Bitmap-stamped trees:** trees and vegetation are composited into the bitmap during redraws, not multiplexed as sprites.
- **Sprite budget for gameplay:** all 8 hardware sprites stay available for golfer, ball, flag, cursor, and effects.
- **Procedural courses:** holes are generated from biome-aware seeds and packed into REU data.
- **Multi-SID audio:** the target hardware can support much richer music and sound than stock C64 assumptions.

## Architecture

See [`c64_golf_rendering_architecture.md`](c64_golf_rendering_architecture.md) for the full technical design.

In brief: the screen is split into a **sky layer** (pre-rendered AFLI panorama, REU-fetched) and a **ground layer** (real-time polygon rendering at 48MHz). The sprite layer is reserved for gameplay elements. Trees, bushes, flowers, and other static vegetation are bitmap stamps composited into the AFLI frame during the per-shot render pass.

## Current Feasibility Status

The project is still in design/proof phase, but the first toolchain and hardware-assumption checks are underway.

- Oscar64 v1.32.271 is installed locally at `.tools/oscar64/oscar64/bin/oscar64.exe`.
- The current proof PRGs compile into `build/`:
  - `hello_test.prg`
  - `polygon_test.prg`
  - `turbo_test.prg`
  - `reu_test.prg`
- Direct REU access is backed by prior Oscar64/no-GEOS work in `C:\Users\marco\Desktop\C64u-Projects\c64uos-simplified`.
- The main remaining technical risk is AFLI: display stability, 8-bank color mapping, sprite coexistence, and AFLI-aware polygon/stamp writes.

See [`docs/feasibility_test_plan.md`](docs/feasibility_test_plan.md) for the current gate-by-gate feasibility plan.

## Development Setup

### Requirements

- Ultimate 64 hardware for decisive testing
- VICE with REU enabled for partial emulator testing
- Oscar64 for C target builds
- ACME or 64tass for timing-critical assembly later
- Python or C tooling for course generation and REU packing
- retropixels for PNG-to-AFLI asset conversion experiments

### Local Oscar64 Proof Build

The workspace-local Oscar64 install can be invoked directly:

```powershell
.\.tools\oscar64\oscar64\bin\oscar64.exe -O2 '-o=build/hello_test.prg' src/c64/game/hello_test.c
```

Additional proof programs live under `src/c64/game/` and output PRGs under `build/`.

### Docker

The repository contains a Docker directory intended for a fuller toolchain setup, but the immediate feasibility work is currently using the workspace-local Oscar64 install. Treat Docker as secondary until the build scripts are refreshed against the current repository layout.

## Toolchain

| Tool | Purpose |
|---|---|
| Oscar64 | C compiler for game logic, renderer proofs, and REU tests |
| ACME / 64tass | Assembly for raster IRQ, music player, and any timing-critical routines |
| VICE | Emulator smoke testing with REU enabled |
| Python or C tools | Course generator, REU packer, AFLI preview |
| retropixels | PNG to AFLI conversion experiments |
| GoatTracker | SID music composition |

## Repository Structure

```text
c64golf/
|-- AGENTS.md
|-- README.md
|-- c64_golf_rendering_architecture.md
|-- docs/
|   |-- feasibility_test_plan.md
|   |-- implementation_plan.md
|   |-- c64_ultimate_reference.md
|   |-- c64_demo_techniques_reference.md
|   `-- reference docs
|-- src/
|   |-- c64/
|   |   |-- game/        Oscar64 C source and proof programs
|   |   `-- asm/         timing-critical assembly later
|   `-- tools/           PC-side course and asset tools
|-- assets/
|-- build/
|-- docker/
`-- test/
```

## Next Steps

1. Run the Phase 1 PRGs on Ultimate 64 hardware and record pass/fail notes.
2. Port the direct REU helper pattern from `c64uos-simplified`.
3. Build the first AFLI display proof.
4. Prove AFLI polygon writes and bitmap-stamp compositing.
5. Integrate sky, ground, stamps, and sprites into one hardware test scene.
