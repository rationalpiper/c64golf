# C64 Ultimate Technical Reference

## Purpose
This document serves as a technical reference for developing games on the C64 Ultimate platform (1541 Ultimate II+ and Ultimate 64). Our goal is to create games superior to any original C64 title by leveraging the expanded hardware capabilities that eliminate the constraints original developers faced.

For C64 Golf v1, treat **Ultimate 64** as the primary target when 48MHz turbo rendering is required. The 1541 Ultimate II+ is still relevant for REU/storage/audio reference material, but it does not provide the `$D031` 48MHz CPU mode on a stock C64.

---

## Hardware Specifications

### 1541 Ultimate II+
Cartridge-based expansion for original C64 hardware.

| Component | Specification |
|-----------|---------------|
| FPGA | Xilinx Spartan XC3S700A (700,000 gates) |
| Total RAM | 32MB SDRAM |
| REU Emulation | Up to 16MB (configurable: 128KB, 256KB, 512KB, 1MB, 2MB, 4MB, 8MB, 16MB) |
| Flash ROM | 2-4MB (firmware, cartridge images) |
| Storage | MicroSD slot, USB 2.0 host (sticks, drives, CD/DVD) |
| File Systems | FAT16, FAT32, exFAT, ISO9660 (Joliet) |
| 1541 Emulation | Two cycle-accurate virtual drives |
| Cartridge Emulation | Action Replay, Final Cartridge III, Retro Replay, Super Snapshot, EasyFlash, generic 8K/16K |
| Audio | Ultimate Audio Module (7 PCM voices from REU), stereo SID emulation |
| Networking | USB-to-Ethernet adapter support |
| Special Features | Ultimate Command Interface (UCI), Ultimate DOS |

### Ultimate 64
Complete FPGA-based C64 motherboard replacement. Includes all 1541 Ultimate II+ features plus:

| Feature | Specification |
|---------|---------------|
| CPU Speed | 1MHz to 48MHz (software controllable via $D031) |
| Speed Levels | 16 levels (0=1MHz, 15=48MHz) |
| SID Support | 2 physical SID sockets + up to 8 emulated "UltiSID" chips |
| Video Output | HDMI digital + analog composite/S-Video |
| Special Video Modes | PAL60, NTSC50 (cross-region compatibility) |
| Joystick Ports | 2x standard 9-pin DB9 |
| Cartridge Slot | Physical slot for real cartridges |
| Bad Line Control | Software-controllable via registers |
| Keyboard | USB keyboard support with mapping |

---

## REU (RAM Expansion Unit) Details

### Memory Architecture
- 16MB = 16,384KB = 256 banks of 64KB each
- Original Commodore REUs: 1700 (128KB), 1764 (256KB), 1750 (512KB)
- C64 Ultimate provides 32x more than largest original REU

### REU Registers ($DF00-$DF0A)
```
$DF00 - Status Register
$DF01 - Command Register
$DF02-$DF03 - C64 Base Address (low/high)
$DF04-$DF06 - REU Base Address (low/mid/high) - 24-bit addressing
$DF07-$DF08 - Transfer Length (low/high)
$DF09 - Interrupt Mask
$DF0A - Address Control
```

### Transfer Commands ($DF01)
```
Bit 7: Execute (1=immediate, 0=wait for $FF00 write)
Bit 6: Reserved
Bit 5: Load (1=don't increment REU address)
Bit 4: Fix C64 address (1=don't increment)
Bits 1-0: Transfer type
  00 = C64 â†’ REU (STASH)
  01 = REU â†’ C64 (FETCH)
  10 = SWAP (exchange)
  11 = VERIFY (compare)
```

### Transfer Speed
- DMA-based, bypasses CPU entirely
- ~1MB/second transfer rate
- Full 64KB swap: ~65ms (3-4 video frames at 50Hz PAL)
- Practical fade transition hides swap completely

### Suggested Memory Organization (16MB)
```
Banks 0-15   (1MB):   Game engine, core code, current level graphics
Banks 16-47  (2MB):   Level data, tilemaps, enemy definitions
Banks 48-79  (2MB):   Demo-style cutscene code and assets
Banks 80-127 (3MB):   Sprite animation frames, character graphics
Banks 128-191 (4MB):  Music, sound effects, voice samples
Banks 192-255 (4MB):  Full-motion video, expansion content
```

---

## CPU Turbo Mode (Ultimate 64 Only)

### Speed Control
Register $D031 controls CPU speed (U64 Turbo Control mode):
```
Value 0:  1MHz (stock C64 speed)
Value 1:  ~2MHz
...
Value 15: 48MHz (maximum)
```

### Required Menu Setting for Software Turbo

For C64 Golf tests that write `$D031`, set the C64U menu:

```
Turbo Control: U64 Turbo Registers
```

The official Ultimate documentation says `$D031` is available only when Turbo Control is set to `U64 Turbo Registers` or `Turbo Enable Bit`; otherwise it reads `$FF` and software writes are ignored. Use `U64 Turbo Registers` for this project because it lets the game choose the exact speed index (`0` through `15`) directly through `$D031`.

Observed hardware result on April 30, 2026: after enabling `U64 Turbo Registers`, `turbo_probe.prg` measured about `13x-14x` speedup across repeated runs. Use the measured value for near-term budgeting until deeper profiling proves otherwise.

### What Gets Accelerated
- CPU instruction execution
- RAM access
- Internal calculations

### What Stays at 1MHz
- VIC-II timing (display)
- SID timing (audio)
- CIA timers
- IEC bus (disk I/O)
- All external I/O

### Best Practices
1. **Drop to 1MHz before I/O operations** - timing-sensitive code breaks at high speed
2. **Use for calculations during non-display time** - AI, pathfinding, physics, decompression
3. **Pre-calculate tables during load screens** - sine tables, lookup tables at 48x speed
4. **AI "thinking" phases** - strategy games can calculate at 48MHz while showing animation at 1MHz

### Bad Line Control
Ultimate 64 can disable bad lines programmatically:
- Normal: VIC-II steals ~40 cycles every 8th raster line
- Disabled: CPU gets full 63 cycles per line
- Combine with turbo for maximum calculation throughput
- Note: Disabling bad lines affects character fetch - use for calculation phases only

---

## Ultimate Audio Module

### Capabilities
- 7 simultaneous PCM sample voices
- Playback directly from REU memory (no CPU overhead)
- Accessible through I/O space registers
- Synchronized with SID output
- Stereo output via dedicated audio jack

### Traditional Sample Playback (for comparison)
```
Method              | Quality | CPU Usage
--------------------|---------|----------
$D418 volume        | 4-bit   | ~20% @ 8KHz
Pulse width mod     | 8-bit   | ~20-40%
Combined waveform   | 8-bit   | ~20-30%
```
Ultimate Audio Module: 8-bit, 0% CPU, multiple simultaneous voices

### Sample Rate Considerations
```
Sample Rate | Cycles/Sample | Quality
------------|---------------|--------
8 KHz       | 125           | Telephone
11 KHz      | 91            | AM Radio
22 KHz      | 45            | FM Radio
44 KHz      | 23            | CD Quality (difficult)
```
With REU streaming, even high sample rates become practical.

---

## Multiple SID Support

### Ultimate 64 Configuration
- 2 physical SID chip sockets (install real 6581/8580)
- Up to 8 emulated "UltiSID" chips
- Configurable SID addresses

### Standard SID Addresses
```
$D400 - Primary SID (always present)
$D420 - Second SID (stereo configurations)
$D500 - Third SID (some demos)
$DE00/$DF00 - Alternative locations
```

### Use Cases
- Stereo music (left/right channel separation)
- Dedicated SID for sound effects (won't interrupt music)
- 9+ voice orchestral arrangements
- Different SID models for different timbres (6581 warmer, 8580 cleaner)

---

## Storage and Loading

### Speed Comparison
```
Method                    | Speed        | Notes
--------------------------|--------------|-------
Original 1541             | ~400 bytes/s | Standard
1541 with fastloader      | 2-10 KB/s    | Varies by loader
Ultimate virtual 1541     | ~10 KB/s     | Emulates timing
Ultimate DMA load         | ~1 MB/s      | Direct to C64 RAM
REU from USB (UCI)        | Very fast    | Fill 16MB in 4-5 seconds
```

### Ultimate Command Interface (UCI)
- Direct file access through I/O space
- Load files from USB directly to REU
- No traditional CBM DOS overhead
- Enables "instant" level loading during gameplay

---

## Our Development Approach

### The Core Problem We're Solving
Original C64 games were compromises because:
1. **Memory**: Only ~40KB for everything (code, graphics, sound, levels)
2. **CPU**: Demo effects need 100% CPU during display; gameplay needs CPU too
3. **Storage**: Slow disk loading breaks immersion
4. **Audio**: Sample playback consumes significant CPU

Demos could achieve amazing effects by dedicating entire machine to visuals.
Games needed CPU/memory for gameplay, so effects were limited.

### Our Solution: Separation Architecture

**Game Mode** (REU Banks 0-15 active in main RAM):
- Tight, responsive gameplay loop
- Standard C64 graphics modes
- Optimized for 50fps gameplay
- Game state preserved in REU bank during cutscenes

**Cutscene Mode** (REU Banks 48+ swapped into main RAM):
- Full demo-quality effects
- All 64KB dedicated to visuals/audio
- Unrolled code, precalculated tables
- No gameplay logic competing for resources

### Transition Flow
```
1. Trigger event (boss defeated, level complete, story point)
2. Save game state to REU (player position, inventory, etc.)
3. Fade screen to black (~500ms)
4. DMA FETCH: Load cutscene from REU to main RAM (~60ms)
5. Execute cutscene (full demo effects possible)
6. Fade screen to black
7. DMA FETCH: Restore game engine from REU (~60ms)
8. Restore game state
9. Resume gameplay
```

Total transition time: ~1 second (mostly intentional fade)

---

## Demo Effects Available for Cutscenes

### Graphics Effects
| Effect | Memory Needed | Notes |
|--------|---------------|-------|
| FLI (Flexible Line Interpretation) | ~8KB | 3 colors + BG per 4x1 cell |
| AFLI (Advanced FLI) | ~16KB | Hires, 2 colors per 8x1 |
| NUFLI | ~32KB | Best quality, no flicker |
| Plasma | ~20KB | Precalc tables + unrolled code |
| DYCP scroller | ~15KB | Shifted font + display code |
| Tech-Tech | ~10KB | Per-line X-scroll |
| Sprite multiplexing | ~8KB | 100+ sprites possible |

### Pre-rendered Content
Store in REU, stream frame-by-frame:
- Rotating 3D objects (pre-rendered at 48MHz or offline)
- Full-motion video (12.5-25 fps practical)
- Complex animations

### Audio in Cutscenes
- Multi-SID orchestral music
- Sampled speech via Ultimate Audio Module
- CD-quality music snippets from REU

---

## Practical Memory Budget Example

### Action-Adventure Game (16MB REU)
```
GAME ENGINE (Banks 0-3, 256KB)
  - Core game loop, physics, collision
  - Player character code and sprites
  - UI rendering, score display
  - Sound effect triggers

CURRENT LEVEL (Banks 4-7, 256KB)
  - Tilemap data
  - Level-specific enemies
  - Background graphics
  - Level music

LEVEL LIBRARY (Banks 8-31, 1.5MB)
  - 24 complete levels ready to swap
  - Each level: ~64KB

ENEMY LIBRARY (Banks 32-39, 512KB)
  - All enemy types, animation frames
  - AI behavior code per enemy type

CUTSCENE: INTRO (Banks 40-43, 256KB)
  - Opening sequence with FLI art
  - DYCP title scroll
  - Narrative text

CUTSCENE: BOSS VICTORIES (Banks 44-51, 512KB)
  - 4 boss victory sequences
  - FLI artwork of each boss
  - Victory music

CUTSCENE: ENDING (Banks 52-59, 512KB)
  - Extended ending sequence
  - FMV-style animation
  - Credits with plasma background

MUSIC LIBRARY (Banks 60-79, 1.25MB)
  - Multiple SID tunes
  - Sampled instruments
  - Voice samples

AUDIO SAMPLES (Banks 80-95, 1MB)
  - Sound effects library
  - Character voices
  - Environmental audio

EXPANSION (Banks 96-255, 10MB)
  - Additional levels
  - Bonus content
  - FMV sequences
```

---

## Development Tools and Workflow

### Recommended Tools
- **Assembler**: Kick Assembler, ACME, 64tass
- **Graphics**: SpritePad, CharPad, Multipaint (FLI/AFLI), NUFLI Editor
- **Music**: GoatTracker, Cheesecutter, DefleMask
- **Emulation**: VICE (with REU support), Hoxs64
- **Real Hardware Testing**: Essential for timing-critical effects

### REU Development in VICE
```
Enable REU: Settings â†’ Cartridge/IO â†’ REU
Size: Select 16384 (16MB)
Test DMA transfers before hardware deployment
```

### Build Pipeline
1. Develop game engine (fits in 64KB)
2. Develop cutscenes as separate 64KB programs
3. Develop level data as loadable banks
4. Create REU image with all banks populated
5. Write loader that initializes REU and manages swaps
6. Test on Ultimate hardware

---

## Key Technical Reminders

### REU Transfer During Display
- Safe to transfer during vertical blank (~1200 cycles)
- Larger transfers will cause visual glitch
- Best practice: fade to black, transfer, fade in

### Turbo Mode Gotchas
- Always return to 1MHz before:
  - IEC bus operations
  - Reading keyboard
  - Any timing-sensitive I/O
- VIC-II registers are fine at high speed
- SID writes are fine (auto-synced)

### Compatibility Notes
- Games require Ultimate hardware (II+ or U64)
- Cannot run on stock C64
- Target audience: Ultimate owners (growing community)
- VICE can emulate for development

### PAL vs NTSC
- Ultimate 64 supports both natively
- PAL60 mode: PAL software on NTSC displays
- NTSC50 mode: NTSC software on PAL displays
- Design for PAL (50Hz), note NTSC runs 20% faster

---

## Quick Reference: Register Addresses

### VIC-II ($D000-$D3FF)
```
$D011 - Control register 1 (YSCROLL, screen height, etc.)
$D012 - Raster line (read current / write IRQ trigger)
$D016 - Control register 2 (XSCROLL, screen width, etc.)
$D018 - Memory pointers (screen, charset)
$D019 - Interrupt status
$D01A - Interrupt enable
$D020 - Border color
$D021 - Background color
```

### SID ($D400-$D7FF)
```
$D400-$D406 - Voice 1
$D407-$D40D - Voice 2
$D40E-$D414 - Voice 3
$D415-$D418 - Filter, volume
```

### REU ($DF00-$DF0A)
```
$DF00 - Status
$DF01 - Command
$DF02-$DF03 - C64 address
$DF04-$DF06 - REU address (24-bit)
$DF07-$DF08 - Transfer length
```

### Ultimate 64 Turbo ($D031)
```
$D031 - Write 0-15 for speed level (0=1MHz, 15=48MHz)
```

---

## Summary

The C64 Ultimate removes every constraint that limited original C64 game development:

| Constraint | Original C64 | C64 Ultimate |
|------------|--------------|--------------|
| RAM | 64KB | 16MB REU (256x) |
| CPU Speed | 1MHz | Up to 48MHz (48x) |
| Storage Speed | ~400 bytes/s | ~1MB/s DMA |
| Audio Samples | Eats CPU | Zero CPU (Ultimate Audio) |
| SID Voices | 3 | 24+ (8 SIDs) |

**Our games will combine:**
- Responsive, polished gameplay (equal to best original titles)
- Demo-quality visual effects (cutscenes, transitions)
- Massive content (50+ levels, multiple endings)
- Rich audio (orchestral music, voice acting)
- Cinematic presentation (FMV, animated sequences)

**The result:** Games that fulfill the C64's potential in ways original developers could only dream of.
