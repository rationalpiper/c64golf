# C64 Golf

A Leaderboard-inspired golf game for the **C64 Ultimate (C64U)**, leveraging the hardware's 16MB REU, 48MHz turbo CPU, and multi-SID audio to produce a visually richer game than any original-hardware title could achieve.

## What Makes This Different

The original Leaderboard (1986) was technically brilliant but severely constrained: 7 polygons per hole, 3–4 second render times, sparse minimalist visuals — all because everything had to fit in 64KB at 1MHz. This project revisits that formula with modern constraints removed:

- **More polygons, instant render** — 48MHz turbo makes real-time 3D feasible at much higher polygon counts
- **Rich sky panoramas** — AFLI pre-rendered panoramas stored in REU, DMA-fetched by facing direction
- **Course variety** — 18+ holes per course, procedurally generated from biome seeds
- **Multitrack SID audio** — up to 6 SID chips for atmospheric music + effects simultaneously
- **Smooth 50fps gameplay** — turbo mode leaves headroom for multiplexed sprites and effects

## Architecture

See [`docs/c64_golf_rendering_architecture.md`](docs/c64_golf_rendering_architecture.md) for the full technical design.

In brief: the screen is split into a **sky layer** (pre-rendered AFLI panorama, REU-fetched) and a **ground layer** (real-time polygon rendering at 48MHz). A sprite layer handles the golfer, ball, flag, and trees.

## Development Setup

### Requirements
- Docker (for the build toolchain)
- C64 Ultimate hardware or VICE emulator for testing

### Build

```bash
cd docker
docker-compose up -d
docker exec -it c64dev bash

# Inside container:
cd /src
make
```

Output PRG is written to `build/golf.prg`.

### Deploy to C64U

```bash
./build/deploy.sh
# Copies golf.prg to USB storage for loading via Ultimate Menu
```

## Toolchain

| Tool | Purpose |
|------|---------|
| Oscar64 | C compiler for game logic (runs at 48MHz turbo) |
| ACME | Assembler for timing-critical code (IRQ, multiplexer, music) |
| VICE | Emulator testing |
| Python (src/tools/) | Course generator, REU packer, AFLI preview |
| GoatTracker | SID music composition |

## Repository Structure

```
c64-golf/
├── CLAUDE.md                    ← Claude CLI context
├── README.md
├── docs/                        ← Design docs and reference
│   ├── c64_golf_rendering_architecture.md
│   ├── game_design_document.md
│   └── [reference docs]
├── src/
│   ├── c64/
│   │   ├── game/                ← Oscar64 C source
│   │   └── asm/                 ← Assembly (IRQ, multiplexer, music, REU)
│   └── tools/                   ← PC-side Python tools
├── assets/
│   ├── courses/                 ← Course seed JSON files
│   ├── sky_panoramas/           ← AFLI panorama source by biome
│   ├── sprites/                 ← SpritePad source files
│   └── music/                   ← GoatTracker source files
├── build/                       ← Makefile, build scripts
├── docker/                      ← Build environment
└── test/                        ← Validation scripts
```

## Status

🟡 **Design phase** — architecture documented, no game code yet written.

Next steps:
1. Flesh out `docs/game_design_document.md` with swing mechanic and scoring decisions
2. PC-side 3D polygon renderer in Python for course preview
3. Port polygon renderer to Oscar64 C targeting C64U
4. Sky panorama pipeline (AFLI source → REU binary)
