# C64 Ultimate Complete Development Reference

*A comprehensive technical reference for developing games on the C64 Ultimate platform*

**Document Version:** 1.0  
**Last Updated:** December 2024

---

## Table of Contents

1. [Executive Summary & Vision](#executive-summary--vision)
2. [Hardware Specifications](#hardware-specifications)
3. [REU (RAM Expansion Unit)](#reu-ram-expansion-unit)
4. [CPU Turbo Mode](#cpu-turbo-mode)
5. [Audio System](#audio-system)
6. [Development Architecture](#development-architecture)
7. [Demo Techniques Reference](#demo-techniques-reference)
8. [Hybrid Sections](#hybrid-sections)
9. [Audio-Visual Complexity Matrix](#audio-visual-complexity-matrix)
10. [Language Choice: C vs Assembly](#language-choice-c-vs-assembly)
11. [Asset Sources](#asset-sources)
12. [Code Libraries](#code-libraries)
13. [Quick Reference](#quick-reference)

---

# Executive Summary & Vision

## Purpose

The C64 Ultimate (1541 Ultimate II+ and Ultimate 64) represents a revolutionary advancement for the Commodore 64 platform. By providing 16MB of RAM expansion, 48MHz CPU acceleration, and modern storage capabilities, it eliminates the fundamental constraints that limited original C64 game development.

**Our vision:** Games that combine the tight, responsive gameplay of classic C64 titles with demo-quality visual effects, cinematic cutscenes, CD-quality audio, and massive game worldsâ€”all running on authentic C64 hardware enhanced by the Ultimate.

## The Memory Revolution

### Original C64 Memory Constraints

The original C64 had only 64KB of RAM, with significant portions reserved for system use, screen memory, and character data. A typical game had approximately 38-45KB available for all code, graphics, sound, and level data combined. This forced developers to make painful trade-offs between graphics quality, audio complexity, level variety, and gameplay sophistication.

Demo programmers faced the same constraints but with different prioritiesâ€”they could dedicate the entire machine to a single effect, using every byte for unrolled code, precalculated tables, and graphics data. This is why demos could achieve visual effects that seemed impossible in games: they had no gameplay logic, no level data, no enemy AI competing for memory.

### 16MB REU: 256x the Memory

The 16MB REU provides 256 times the memory of the original C64. This isn't just "more memory"â€”it's a fundamental paradigm shift that eliminates memory as a constraint entirely.

## What This Enables

For the first time, we can create games that combine:

- The tight, responsive gameplay of the best original C64 titles
- The visual spectacle of demoscene productions
- Massive game worlds with dozens of unique levels
- CD-quality audio with sampled voices and orchestral music
- Cinematic cutscenes that rival 16-bit consoles

These games will still run on authentic C64 hardware (with the Ultimate). They will still use the VIC-II and SID the way they were meant to be used. They will still *feel* like C64 games. But they will be better than any C64 game that has ever existedâ€”because they won't be limited by constraints that no longer apply.

**The C64 Ultimate doesn't just preserve the C64â€”it fulfills its potential.**

---

# Hardware Specifications

## 1541 Ultimate II+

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

## Ultimate 64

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

# REU (RAM Expansion Unit)

## Memory Architecture

- 16MB = 16,384KB = 256 banks of 64KB each
- Original Commodore REUs: 1700 (128KB), 1764 (256KB), 1750 (512KB)
- C64 Ultimate provides 32x more than largest original REU

## REU Registers ($DF00-$DF0A)

```
$DF00 - Status Register
$DF01 - Command Register
$DF02-$DF03 - C64 Base Address (low/high)
$DF04-$DF06 - REU Base Address (low/mid/high) - 24-bit addressing
$DF07-$DF08 - Transfer Length (low/high)
$DF09 - Interrupt Mask
$DF0A - Address Control
```

## Transfer Commands ($DF01)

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

## Transfer Speed

- DMA-based, bypasses CPU entirely
- ~1MB/second transfer rate
- Full 64KB swap: ~65ms (3-4 video frames at 50Hz PAL)
- Practical fade transition hides swap completely

## Suggested Memory Organization (16MB)

```
Banks 0-15   (1MB):   Game engine, core code, current level graphics
Banks 16-47  (2MB):   Level data, tilemaps, enemy definitions
Banks 48-79  (2MB):   Demo-style cutscene code and assets
Banks 80-127 (3MB):   Sprite animation frames, character graphics
Banks 128-191 (4MB):  Music, sound effects, voice samples
Banks 192-255 (4MB):  Full-motion video, expansion content
```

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

# CPU Turbo Mode

*(Ultimate 64 Only)*

## Speed Control

Register $D031 controls CPU speed (U64 Turbo Control mode):

```
Value 0:  1MHz (stock C64 speed)
Value 1:  ~2MHz
...
Value 15: 48MHz (maximum)
```

## What Gets Accelerated

- CPU instruction execution
- RAM access
- Internal calculations

## What Stays at 1MHz

- VIC-II timing (display)
- SID timing (audio)
- CIA timers
- IEC bus (disk I/O)
- All external I/O

## Best Practices

1. **Drop to 1MHz before I/O operations** - timing-sensitive code breaks at high speed
2. **Use for calculations during non-display time** - AI, pathfinding, physics, decompression
3. **Pre-calculate tables during load screens** - sine tables, lookup tables at 48x speed
4. **AI "thinking" phases** - strategy games can calculate at 48MHz while showing animation at 1MHz

## Bad Line Control

Ultimate 64 can disable bad lines programmatically:

- Normal: VIC-II steals ~40 cycles every 8th raster line
- Disabled: CPU gets full 63 cycles per line
- Combine with turbo for maximum calculation throughput
- Note: Disabling bad lines affects character fetch - use for calculation phases only

---

# Audio System

## Ultimate Audio Module

### Capabilities

- 7 simultaneous PCM sample voices
- Playback directly from REU memory (no CPU overhead)
- Accessible through I/O space registers
- Synchronized with SID output
- Stereo output via dedicated audio jack

### Traditional Sample Playback (for comparison)

| Method | Quality | CPU Usage |
|--------|---------|-----------|
| $D418 volume | 4-bit | ~20% @ 8KHz |
| Pulse width mod | 8-bit | ~20-40% |
| Combined waveform | 8-bit | ~20-30% |

**Ultimate Audio Module:** 8-bit, 0% CPU, multiple simultaneous voices

### Sample Rate Considerations

| Sample Rate | Cycles/Sample | Quality |
|-------------|---------------|---------|
| 8 KHz | 125 | Telephone |
| 11 KHz | 91 | AM Radio |
| 22 KHz | 45 | FM Radio |
| 44 KHz | 23 | CD Quality (difficult) |

With REU streaming, even high sample rates become practical.

## Multiple SID Support

### Ultimate 64 Configuration

- 2 physical SID chip sockets (install real 6581/8580)
- Up to 8 emulated "UltiSID" chips
- Configurable SID addresses

### Multi-SID Configuration

| SID | Address | Voices | Notes |
|-----|---------|--------|-------|
| SID 1 | $D400 | 3 | Always present |
| SID 2 | $D420 | 3 | Standard stereo location |
| SID 3 | $D440 | 3 | Extended |
| SID 4 | $D460 | 3 | Extended |
| SID 5 | $D480 | 3 | Extended |
| SID 6 | $D4A0 | 3 | Extended |
| SID 7 | $D4C0 | 3 | Extended |
| SID 8 | $D4E0 | 3 | Extended |

**Total: 24 voices** (vs. 3 on original C64)

### Use Cases

- Stereo music (left/right channel separation)
- Dedicated SID for sound effects (won't interrupt music)
- 9+ voice orchestral arrangements
- Different SID models for different timbres (6581 warmer, 8580 cleaner)

## SID Register Map (Per SID)

```
$00-$06: Voice 1 (Freq Lo/Hi, PW Lo/Hi, Control, AD, SR)
$07-$0D: Voice 2
$0E-$14: Voice 3
$15: Filter Cutoff Lo
$16: Filter Cutoff Hi  
$17: Filter Resonance + Voice Enable
$18: Volume + Filter Mode
$19-$1C: Misc (Paddle, Oscillator 3, Envelope 3)
```

## SID Instrument Design Patterns

### Basic Lead Sound
```
Wavetable:
01: 41 00   ; Pulse + Gate, no note change
02: 40 00   ; Pulse (sustain)
03: FF      ; Loop to row 02

Pulsetable:
01: 80 00   ; Set pulse width to $800 (50%)
02: 01 02   ; Modulate pulse width slowly
03: FF      ; Loop

AD: $00 (instant attack, no decay)
SR: $A9 (medium sustain, medium release)
```

### Arpeggio Chord
```
Wavetable:
01: 41 00   ; Root note
02: 40 04   ; +4 semitones (major third)
03: 40 07   ; +7 semitones (fifth)
04: 40 00   ; Back to root
05: FE 01   ; Jump to row 01

Speed: Use funktempo for fast arpeggios
```

### Bass Drum
```
Wavetable:
01: 81 30   ; Noise + high pitch
02: 21 10   ; Saw + medium pitch
03: 11 00   ; Triangle + low pitch
04: 10 00   ; Triangle sustain
05: 00      ; Release

AD: $09 (fast attack, medium decay)
SR: $00 (no sustain, instant release)
```

## Sound Effect Recipes

### Laser Shot
```
AD: $08, SR: $00
Wavetable:
01: 21 30   ; Saw, high pitch
02: 20 E0   ; Pitch bend down fast
03: 20 F0   ; Continue down
04: 00      ; End
```

### Explosion
```
AD: $00, SR: $00
Wavetable:
01: 81 10   ; Noise, medium pitch
02: 80 F8   ; Pitch down
03: 80 FC   ; Slower pitch down
04: 00      ; End

Filtertable:
01: 90 FF   ; High cutoff
02: 01 E0   ; Sweep down
03: FF      ; Loop
```

### Jump
```
AD: $00, SR: $90
Wavetable:
01: 11 10   ; Triangle, low
02: 10 08   ; Pitch up
03: 10 04   ; Slower up
04: 00      ; End
```

### Coin Pickup
```
AD: $09, SR: $00
Wavetable:
01: 41 30   ; Pulse, C6
02: 40 37   ; G6 (+7)
03: 40 3C   ; C7 (+12)
04: 00      ; End
```

---

# Development Architecture

## The Core Problem We're Solving

Original C64 games were compromises because:

1. **Memory**: Only ~40KB for everything (code, graphics, sound, levels)
2. **CPU**: Demo effects need 100% CPU during display; gameplay needs CPU too
3. **Storage**: Slow disk loading breaks immersion
4. **Audio**: Sample playback consumes significant CPU

Demos could achieve amazing effects by dedicating entire machine to visuals.
Games needed CPU/memory for gameplay, so effects were limited.

## Our Solution: Separation Architecture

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

## Transition Flow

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

## Demo Effects Available for Cutscenes

| Effect | Memory Needed | Notes |
|--------|---------------|-------|
| FLI (Flexible Line Interpretation) | ~8KB | 3 colors + BG per 4x1 cell |
| AFLI (Advanced FLI) | ~16KB | Hires, 2 colors per 8x1 |
| NUFLI | ~32KB | Best quality, no flicker |
| Plasma | ~20KB | Precalc tables + unrolled code |
| DYCP scroller | ~15KB | Shifted font + display code |
| Tech-Tech | ~10KB | Per-line X-scroll |
| Sprite multiplexing | ~8KB | 100+ sprites possible |

## Storage and Loading

### Speed Comparison

| Method | Speed | Notes |
|--------|-------|-------|
| Original 1541 | ~400 bytes/s | Standard |
| 1541 with fastloader | 2-10 KB/s | Varies by loader |
| Ultimate virtual 1541 | ~10 KB/s | Emulates timing |
| Ultimate DMA load | ~1 MB/s | Direct to C64 RAM |
| REU from USB (UCI) | Very fast | Fill 16MB in 4-5 seconds |

---

# Demo Techniques Reference

## VIC-II Chip Overview

The MOS 6567/6569 VIC-II is the C64's video chip and is central to all demo effects.

### Key Registers

- `$D011` - Screen control register 1 (YSCROLL, display enable, bitmap mode, extended color, 25/24 rows)
- `$D012` - Raster line counter (read current line, write to set IRQ trigger)
- `$D016` - Screen control register 2 (XSCROLL, multicolor, 40/38 columns)
- `$D018` - Memory setup (screen RAM and charset/bitmap location)
- `$D020` - Border color
- `$D021` - Background color 0

### Timing Constants (PAL)

- 63 CPU cycles per raster line
- 312 raster lines per frame (lines 0-311)
- ~985,248 Hz CPU clock
- 50 Hz frame rate
- Bad lines: ~23 cycles available (VIC steals ~40 cycles)

### Timing Constants (NTSC)

- 65 CPU cycles per raster line
- 263 raster lines per frame
- ~1,022,727 Hz CPU clock
- 60 Hz frame rate

## Bad Lines

Bad lines occur every 8 raster lines when the VIC-II fetches character data. During a bad line, the CPU only has ~23 cycles instead of 63.

**Bad Line Condition:**
```
(RASTER & 7) == (YSCROLL & 7)
```

Bad lines can be suppressed or delayed by manipulating the YSCROLL bits of $D011, which enables techniques like FLD and VSP.

## Graphics Modes

### Standard Graphics Modes

**Character Mode (Standard):**
- 40Ã—25 characters, 320Ã—200 pixels
- 2 colors per 8Ã—8 character cell
- Screen RAM: character codes
- Color RAM at $D800: foreground color per character

**Multicolor Character Mode:**
- 40Ã—25 characters, 160Ã—200 effective pixels (double-wide pixels)
- 4 colors per 4Ã—8 cell: background ($D021), multicolor 1 ($D022), multicolor 2 ($D023), color RAM
- Color RAM values 0-7 select MC mode; 8-15 select hires

**Bitmap Mode (Hires):**
- 320Ã—200 pixels
- 2 colors per 8Ã—8 cell (from screen RAM)
- 8000 bytes for bitmap data

**Bitmap Mode (Multicolor):**
- 160Ã—200 effective pixels
- 4 colors per 4Ã—8 cell

### FLI (Flexible Line Interpretation)

FLI increases color resolution by switching screen RAM location on every raster line, allowing different colors per 8Ã—1 pixel strip instead of 8Ã—8 block.

**How It Works:**
1. Set up 8 different screen RAM banks
2. On each raster line, modify $D018 to point to the next bank
3. This must be done cycle-precisely to avoid visual artifacts

**FLI Bug:**
- The leftmost 3 character columns (24 pixels) display garbage
- This is unavoidable and called the "FLI bug"
- Usually hidden with sprites or made black

**Memory Requirements:**
- 8 Ã— 1000 bytes = 8KB for screen RAM
- 8KB for bitmap
- Total: ~16KB+ for a single FLI image

### NUFLI Details

NUFLI achieves near-photographic quality by combining:
- AFLI base (hires FLI)
- FLI on every second (even) line
- 6 hires sprites (double-wide) as underlays
- Sprite colors can change every other line
- Sprite crunching to repeat sprites vertically

**Color Capability:**
- Up to 16 colors per 8-pixel horizontal segment
- 320Ã—200 resolution maintained
- No flicker (unlike IFLI)

## Sprite Techniques

### Basic Sprite Configuration

**Hardware Limits:**
- 8 hardware sprites (0-7)
- 24Ã—21 pixels each (63 bytes per definition)
- Sprite pointers at screen RAM + $3F8-$3FF

**Sprite Registers:**
- `$D000-$D00F` - X/Y positions (pairs for sprites 0-7)
- `$D010` - X position MSB (bit 8 for each sprite)
- `$D015` - Sprite enable
- `$D017` - Y expansion
- `$D01B` - Sprite-background priority
- `$D01C` - Multicolor mode
- `$D01D` - X expansion
- `$D025-$D026` - Sprite multicolor colors
- `$D027-$D02E` - Individual sprite colors

### Sprite Multiplexing

Multiplexing reuses the 8 hardware sprites to display more than 8 sprites on screen.

**Principle:**
1. Sort sprites by Y-coordinate (top to bottom)
2. Display first 8 sprites
3. When a sprite finishes displaying (current raster > sprite Y + 21), reprogram it for the next sprite in the sorted list
4. Repeat using raster interrupts

**Implementation Steps:**
1. **Sorting:** Use insertion sort or radix sort for Y-coordinates
2. **Scheduling:** Determine which physical sprite displays which virtual sprite
3. **IRQ Handling:** Set interrupt for next sprite change
4. **Register Updates:** Update X, Y, pointer, color, etc.

**Limits:**
- Maximum ~8 sprites per raster line (hardware limit)
- Practical maximum: 30-50 sprites on screen total
- More sprites = more CPU overhead

### Sprite Stretching

Sprites can be vertically "stretched" by manipulating the Y-expansion register ($D017).

**Technique:**
1. Set sprite Y-expand bit
2. On each raster line, clear and re-set the Y-expand bit
3. VIC thinks it's still on the first line of the expanded sprite
4. Sprite data repeats, effectively stretching the sprite

## Border Effects

### Opening the Top/Bottom Borders

The VIC-II can be tricked into not drawing the vertical borders.

**Technique:**
1. At raster line $F2-$FA (bottom of screen area), switch from 25 to 24 row mode
2. VIC thinks it already started the border
3. Switch back to 25 rows at the top of the screen

**Code Pattern:**
```assembly
; At raster ~$FA (during last character row)
    LDA $D011
    AND #%11110111  ; Clear bit 3 (24 rows)
    STA $D011
    
; At raster ~$33 (top of screen)
    LDA $D011
    ORA #%00001000  ; Set bit 3 (25 rows)
    STA $D011
```

### Opening the Side Borders

More difficult than vertical borders; requires cycle-exact timing on every raster line.

**Technique:**
1. At the exact cycle where VIC checks for border start, switch from 40 to 38 columns
2. VIC misses the border trigger
3. Must be done on every single raster line

## Scrolling Techniques

### Hardware Scrolling

**Horizontal Scroll ($D016 bits 0-2):**
- Values 0-7 shift screen content 0-7 pixels right
- After reaching 7, shift characters in RAM and reset to 0

**Vertical Scroll ($D011 bits 0-2):**
- Values 0-7 shift screen content 0-7 pixels down
- After reaching 7, scroll character data and reset to 0

### DYCP (Different Y Character Positions)

A horizontal scroller where each character can have an independent Y position.

**Character-Based Approach:**
1. Use a matrix of character codes (e.g., 40 columns Ã— 6 rows)
2. Each column uses 2 consecutive character definitions
3. Plot each text character into the charset at varying Y offsets
4. Characters appear to bob up and down independently

### Tech-Tech Effect

Per-line horizontal scrolling creating wave/wobble effects.

**Implementation:**
1. Set up stable raster timing
2. On each raster line, modify XSCROLL ($D016 bits 0-2)
3. Values from a sine table create smooth waves

## FLD (Flexible Line Distance)

Delays bad lines to move character rows down or create gaps.

**Technique:**
1. Before each potential bad line, set YSCROLL to avoid the bad line condition
2. Character row doesn't start; VIC outputs background
3. Can delay rows by any number of lines

**Uses:**
- Scroll screen content up/down smoothly
- Create visual gaps
- Venetian blind effects
- Logo bouncing

## Raster Interrupts

### Setup

```assembly
    SEI
    LDA #$7F
    STA $DC0D       ; Disable CIA interrupts
    LDA #<irq
    STA $0314
    LDA #>irq
    STA $0315
    LDA #$01
    STA $D01A       ; Enable raster IRQ
    LDA #$80        ; Raster line 128
    STA $D012
    LDA $D011
    AND #$7F
    STA $D011       ; Clear raster line bit 8
    CLI
```

### IRQ Handler

```assembly
irq:
    LDA #$01
    STA $D019       ; Acknowledge IRQ
    ; ... do stuff ...
    JMP $EA31       ; Return through KERNAL
```

### Stable Raster (Double IRQ)

Standard IRQ entry has 0-7 cycle jitter due to instruction timing variation.

**Double IRQ Technique:**
1. First IRQ sets up second IRQ for next raster line
2. First IRQ enables interrupts and executes NOP slide
3. Second IRQ triggers during NOP slide
4. Read $D012 to determine which cycle we're on
5. Branch to correct path (2 or 3 cycle difference)

**Result:** Cycle-exact timing, required for:
- Side border opening
- Mid-line color splits
- Precise tech-tech effects

## Effect Difficulty Levels

### Beginner
- Simple raster bars (no stable raster needed)
- Text scroller (hardware scroll only)
- Static FLI picture display
- Color cycling/washing

### Intermediate
- Smooth multi-color raster bars
- DYCP scroller
- Sprite multiplexer
- Top/bottom border opening
- FLD effects
- Plasma effect

### Advanced
- Side border opening
- Tech-tech effects
- VSP scrolling
- Sprite stretching/crunching
- Combined effects (music + full-screen effects)

### Expert
- NUFLI display
- MISC (Massively Interleaved Sprite Crunch)
- AGSP scrolling
- Full-screen bitmap scrolling in borders
- Real-time 3D calculations
- Multiple simultaneous complex effects

---

# Hybrid Sections

## The Interactivity Spectrum

Rather than a binary gameplay/cutscene toggle, consider a spectrum:

```
FULL GAMEPLAY â†â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â†’ FULL CUTSCENE
     â”‚                                                      â”‚
  Complex AI                                           Zero input
  Collision detection                                  100% to visuals
  Physics                                              Full memory swap
  Multiple enemies                                     Unrolled code
  Responsive input                                     
     â”‚                                                      â”‚
     â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ HYBRID SECTIONS â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                              â”‚
                    Limited interaction
                    Simplified game logic
                    Partial demo effects
                    Split-screen possible
```

### Spectrum Levels

| Level | Player Interaction | Game Logic | Effects Available |
|-------|-------------------|------------|-------------------|
| 0 | None (cutscene) | None | All |
| 1 | Single button to skip/continue | Minimal | Nearly all |
| 2 | Move in one direction | Trivial bounds check | Most effects |
| 3 | Free movement, no obstacles | Position update only | Many effects |
| 4 | Movement + simple action | Basic collision | Medium effects |
| 5 | Movement + multiple actions | Some AI/physics | Limited effects |
| 6+ | Full gameplay | Complete engine | Minimal effects |

**Hybrid sections occupy levels 1-5.**

## The Core Constraint: CPU Cycles

### PAL Timing Budget (per frame)

```
Total cycles per frame:     ~19,656 (63 cycles Ã— 312 lines)
Minus vertical blank:       ~1,200 available outside display
Minus bad lines (25):       ~1,000 stolen by VIC-II
â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
Practical display-time:     ~17,500 cycles
```

### Typical CPU Usage

| Task | Cycles/Frame | % of Budget |
|------|--------------|-------------|
| **Simple joystick read** | 50-100 | <1% |
| **Update 1 sprite position** | 30-50 | <1% |
| **Bounds checking** | 50-100 | <1% |
| **Raster bar colors** | 200-400 | 1-2% |
| **Color cycling** | 100-200 | ~1% |
| **Hardware scroll update** | 100-200 | ~1% |
| **Plasma calculation (per-cell)** | 3,000-5,000 | 15-25% |
| **DYCP character plotting** | 4,000-8,000 | 20-40% |
| **Sprite multiplexer (20 sprites)** | 2,000-4,000 | 10-20% |
| **Enemy AI (per enemy)** | 200-500 | 1-3% each |
| **Collision detection (per pair)** | 100-300 | ~1% each |
| **Physics update** | 500-2,000 | 3-10% |
| **FLI display** | 15,000+ | 80%+ |
| **Side border opening** | 17,000+ | 90%+ |

**Key insight:** Simple movement (joystick + sprite update + bounds) uses only 2-5% of the frame. This leaves 95%+ for effects.

## Effect Compatibility Matrix

### With Simple Movement (Joystick + Sprite + Bounds Only)

| Effect | Compatible | Notes |
|--------|------------|-------|
| Raster bars | âœ… Yes | Only per-line color writes |
| Color cycling/washing | âœ… Yes | Once-per-frame palette update |
| Top/bottom border open | âœ… Yes | Only 2 precise raster triggers |
| Hardware scroll | âœ… Yes | Register write per frame |
| Simple starfield | âœ… Yes | Character mode, minimal updates |
| Split-screen mode switch | âœ… Yes | Single IRQ at boundary |
| Sprite multiplexing (8-16) | âœ… Yes | Manageable IRQ overhead |
| Plasma (partial screen) | âš ï¸ Partial | Upper half only, pre-calc in vblank |
| DYCP scroller | âš ï¸ Partial | In non-gameplay screen zone |
| Tech-tech (partial) | âš ï¸ Partial | Limited lines, careful timing |
| FLD effects | âš ï¸ Partial | During player-free zones |
| Full plasma (40Ã—25) | âŒ No | Too many cycles |
| FLI/NUFLI | âŒ No | Constant $D018 switching |
| Side border opening | âŒ No | Cycle-exact every line |
| Full tech-tech | âŒ No | Per-line timing conflicts |

## Design Pattern Catalog

### Pattern 1: Split-Screen Zones

**Concept:** Divide screen into "effect zone" and "gameplay zone." Full demo effects run in one area while simple gameplay occurs in another.

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚                                     â”‚
â”‚         EFFECT ZONE                 â”‚  â† Raster IRQ handles effects
â”‚    (Plasma, DYCP, raster bars)      â”‚     Lines 50-150
â”‚                                     â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤  â† Mode switch at raster 150
â”‚                                     â”‚
â”‚         GAMEPLAY ZONE               â”‚  â† Standard character mode
â”‚    (Player sprite, simple tiles)    â”‚     Lines 150-250
â”‚                                     â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

### Pattern 2: Cinematic Corridor

**Concept:** Player walks through a visually spectacular area with no gameplay challenges. Movement is the only interaction.

**Player Interaction:**
- Joystick left/right to walk
- Character auto-animates
- Screen scrolls when reaching edge
- Exit triggers when reaching end

**What's NOT happening:**
- No enemies
- No jumping
- No collision with hazards
- No inventory/interaction
- No AI processing

**CPU Budget:**
```
Joystick read:          ~50 cycles
Sprite position update: ~40 cycles
Animation frame select: ~30 cycles
Bounds check:           ~50 cycles
Scroll trigger check:   ~30 cycles
â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
Total gameplay:         ~200 cycles (~1% of frame)
Remaining for effects:  ~17,300 cycles (99%)
```

### Pattern 3: Effect Overlay

**Concept:** Simple raster effects applied across the entire screen during gameplay.

```
Normal gameplay screen, but:
- Border pulses red when health is low
- Background color cycles through underwater palette
- Screen edges have gradient raster bars
- "Power-up active" causes rainbow border effect
```

### Pattern 4: Window Mode

**Concept:** Game plays in a smaller viewport, with demo effects filling the border/frame area.

### Pattern 5: Alternating Frame Budget

**Concept:** Dedicate alternate frames to different tasks. Even frames: gameplay update. Odd frames: effect update. Each runs at 25fps, appears smooth.

### Pattern 6: Turbo-Assisted Hybrid

**Concept:** Use Ultimate 64's 48MHz turbo mode during vblank to pre-calculate effect data, leaving full frame time for both effects and gameplay at 1MHz.

**What This Enables:**
- Plasma with full 40Ã—25 coverage + gameplay
- DYCP scroller + responsive controls
- Complex animated effects + enemy AI
- Essentially "free" effect calculations

---

# Audio-Visual Complexity Matrix

## The Fundamental Budget

### PAL Frame Budget: ~19,656 cycles

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚                    CYCLE BUDGET PER FRAME                   â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚  Total available:              ~19,656 cycles               â”‚
â”‚  Minus VIC-II bad lines:       ~1,000 cycles                â”‚
â”‚  â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€              â”‚
â”‚  Practical budget:             ~18,500 cycles (100%)        â”‚
â”‚                                                             â”‚
â”‚  Divided among:                                             â”‚
â”‚    â€¢ Graphics effects          (variable)                   â”‚
â”‚    â€¢ Gameplay logic            (variable)                   â”‚
â”‚    â€¢ Audio player routines     (variable)                   â”‚
â”‚    â€¢ System overhead           (~2-3%)                      â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

### Key Insight: Ultimate Audio Module

Traditional sample playback consumed 20-80% CPU. The **Ultimate Audio Module eliminates this entirely** by playing samples directly from REU via DMA. This changes everythingâ€”samples are now "free."

However, **SID music players still require CPU time** regardless of whether you're using real SIDs or emulated UltiSIDs.

## Audio Complexity Levels

| Level | Configuration | CPU Cost | Best Used For |
|-------|---------------|----------|---------------|
| **A: Maximum** | 6-8 SIDs, complex player, samples | 20-25% | Title screens, credits, cutscenes |
| **B: High** | 4-6 SIDs, moderate player, SFX | 12-18% | Hybrid sections, story moments |
| **C: Moderate** | 2-3 SIDs, standard player | 8-12% | Standard gameplay, exploration |
| **D: Efficient** | 1-2 SIDs, lightweight player | 5-8% | Intense action, boss battles |
| **E: Minimal** | 1 SID, minimal player | 2-4% | Maximum graphics mode |
| **F: Silent** | Static drone or silence | 0-1% | FLI sequences, dramatic moments |

## Graphics Complexity Levels

| Level | Characteristics | CPU Cost |
|-------|-----------------|----------|
| **1: Full Demo** | FLI/NUFLI, side borders, full tech-tech | 80-95% |
| **2: Heavy Effects** | Full plasma, DYCP, 30+ multiplexed sprites | 60-80% |
| **3: Moderate Effects** | Split-screen, partial effects, parallax | 40-60% |
| **4: Enhanced Gameplay** | Scrolling + parallax, 8-15 sprites, raster colors | 25-40% |
| **5: Standard Gameplay** | Hardware scrolling, 8 sprites, simple rasters | 15-25% |
| **6: Minimal Graphics** | Static/simple background, few sprites, menus | 5-15% |

## The Compatibility Matrix

```
                    GRAPHICS/INTERACTION COMPLEXITY
                    â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
                    Level 1   Level 2   Level 3   Level 4   Level 5   Level 6
                    Full Demo Heavy Fx  Moderate  Enhanced  Standard  Minimal
                    (80-95%)  (60-80%)  (40-60%)  (25-40%)  (15-25%)  (5-15%)
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¬â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ AUDIO           â”‚         â”‚         â”‚         â”‚         â”‚         â”‚         â”‚
â”‚ COMPLEXITY      â”‚         â”‚         â”‚         â”‚         â”‚         â”‚         â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level A (20-25%)â”‚   âŒ    â”‚   âŒ    â”‚   âš ï¸    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level B (12-18%)â”‚   âŒ    â”‚   âš ï¸    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level C (8-12%) â”‚   âš ï¸    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level D (5-8%)  â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level E (2-4%)  â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ Level F (0-1%)  â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚   âœ…    â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”´â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜

Legend:
  âœ… = Comfortable fit, room to spare
  âš ï¸ = Possible but tight, requires careful optimization
  âŒ = Not feasible, over budget
```

## Quick Reference

### "What audio can I afford?"

| If graphics/interaction is... | You can afford audio level... |
|-------------------------------|-------------------------------|
| Full demo effects (FLI, side borders) | E-F (Minimal/Silent) |
| Heavy effects (full plasma, DYCP) | D-E (Efficient/Minimal) |
| Split-screen hybrid | B-C (High/Moderate) |
| Enhanced gameplay | B-C (High/Moderate) |
| Standard gameplay | A-C (Maximum to Moderate) |
| Menus/dialogue/loading | A (Maximum) |

### "What graphics can I afford?"

| If audio is... | You can afford graphics level... |
|----------------|----------------------------------|
| Maximum (8 SIDs, 20-25%) | 4-6 (Enhanced to Minimal) |
| High (4-6 SIDs, 12-18%) | 3-6 (Moderate to Minimal) |
| Moderate (2-3 SIDs, 8-12%) | 2-6 (Heavy effects to Minimal) |
| Efficient (1-2 SIDs, 5-8%) | 1-6 (Full demo to Minimal) |
| Minimal (1 SID, 2-4%) | 1-6 (Anything) |

---

# Language Choice: C vs Assembly

## Overview

Our development strategy uses a **hybrid approach**: C for game logic and rapid iteration, assembly for timing-critical code and demo effects. The C64 Ultimate's turbo mode makes C viable for far more than on original hardware.

## When to Use Assembly (ACME/64tass)

**ALWAYS use assembly for:**

| Component | Reason |
|-----------|--------|
| Raster interrupt handlers | Cycle-exact timing required |
| Sprite multiplexer | Must hit precise raster lines |
| Demo effects (plasma, DYCP, FLI) | Every cycle counts |
| Music/sound player | Timing-critical playback |
| Stable raster setup | Double-IRQ technique needs exact cycles |
| Border opening tricks | Cycle-exact $D011/$D016 manipulation |
| REU DMA routines | Critical timing for transfers |
| Inner loops (pixel plotting, scrolling) | Performance-critical |

## When to Use C (Oscar64)

**PREFER C for:**

| Component | Reason |
|-----------|--------|
| Game state machine | Complex logic, easy to maintain |
| AI/pathfinding | Algorithms benefit from C expressiveness |
| Menu systems | Not timing-critical, easier iteration |
| Inventory/stats management | Data structure manipulation |
| Save/load systems | File handling, data serialization |
| Level parsing | Complex data processing |
| Collision response logic | After detection (detection itself may be asm) |
| Turbo-mode calculations | 48MHz makes C fast enough |
| Dialog/text systems | String handling easier in C |
| Prototyping | Faster iteration, then optimize to asm if needed |

## Oscar64 Compiler

Oscar64 is a modern, optimizing C99/C++ compiler specifically designed for the C64.

**Key Features:**
- C99 standard with some C++ features
- Aggressive optimization (-O2, -O3)
- Native C64 headers: `<c64/vic.h>`, `<c64/sid.h>`, `<c64/cia.h>`
- REU support with `-tm=reu` target mode
- Inline assembly support
- Generates efficient 6502 code

**Compilation Examples:**
```bash
# Standard optimized build
oscar64 -O2 -o game.prg game.c

# Maximum optimization
oscar64 -O3 -o game.prg game.c

# With REU target mode
oscar64 -O2 -tm=reu -o game.prg game.c
```

## Hybrid Architecture

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚                      GAME STRUCTURE                             â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”   â”‚
â”‚  â”‚              ASSEMBLY LAYER (Low-Level)                 â”‚   â”‚
â”‚  â”‚  â€¢ IRQ handlers (raster, timer)                         â”‚   â”‚
â”‚  â”‚  â€¢ Sprite multiplexer                                   â”‚   â”‚
â”‚  â”‚  â€¢ Music player (call once per frame)                   â”‚   â”‚
â”‚  â”‚  â€¢ Scroll routines                                      â”‚   â”‚
â”‚  â”‚  â€¢ REU transfer routines                                â”‚   â”‚
â”‚  â”‚  â€¢ Collision detection (box/pixel level)                â”‚   â”‚
â”‚  â”‚  â€¢ Character/tile plotting                              â”‚   â”‚
â”‚  â”‚  â€¢ Demo effects (cutscene code)                         â”‚   â”‚
â”‚  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜   â”‚
â”‚                          â†‘                                      â”‚
â”‚                    Function Calls                               â”‚
â”‚                          â†“                                      â”‚
â”‚  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”   â”‚
â”‚  â”‚                C LAYER (High-Level)                     â”‚   â”‚
â”‚  â”‚  â€¢ Main game loop                                       â”‚   â”‚
â”‚  â”‚  â€¢ Game state machine                                   â”‚   â”‚
â”‚  â”‚  â€¢ Player logic (not movement math)                     â”‚   â”‚
â”‚  â”‚  â€¢ Enemy AI and behavior                                â”‚   â”‚
â”‚  â”‚  â€¢ Level management                                     â”‚   â”‚
â”‚  â”‚  â€¢ Inventory system                                     â”‚   â”‚
â”‚  â”‚  â€¢ Menu/UI logic                                        â”‚   â”‚
â”‚  â”‚  â€¢ Save/load game                                       â”‚   â”‚
â”‚  â”‚  â€¢ Collision RESPONSE (after detection)                 â”‚   â”‚
â”‚  â”‚  â€¢ Turbo-mode calculations                              â”‚   â”‚
â”‚  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜   â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

## Performance Guidelines

**Typical Cycle Budgets (per frame at 1MHz):**
```
Total cycles per PAL frame:     ~19,656
Minus VIC bad lines:            ~1,000
Available for code:             ~18,500

Budget allocation:
  Music player:                 ~1,000-2,000 cycles
  Sprite multiplexer:           ~2,000-4,000 cycles
  Scroll update:                ~500-1,000 cycles
  Collision detection:          ~1,000-2,000 cycles
  â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
  Remaining for game logic:     ~8,500-14,000 cycles
```

C code is roughly 2-5x slower than hand-optimized assembly. With ~10,000 cycles for game logic, C is viable for most game logic if critical paths are in assembly.

**Turbo Mode Changes Everything:**
At 48MHz, you have ~888,000 cycles per frame equivalent. Complex C algorithms that would be impossible at 1MHz become trivial.

---

# Asset Sources

## Sprites

### Primary Sources

| Source | URL | Content |
|--------|-----|---------|
| **Spriters Resource** | spriters-resource.com/commodore_64/ | 320+ sprite assets from 121 games |
| **Code-Cop Gallery** | home-2002.code-cop.org/c64/ | 50+ animated sprites, binary format |
| **OpenGameArt** | opengameart.org/art-search?keys=c64 | Community assets, clear licensing |
| **itch.io** | itch.io/game-assets/free/tag-commodore-64 | Modern C64-styled assets |

## Character Sets / Fonts

| Source | URL | Content |
|--------|-----|---------|
| **Code-Cop** | home-2002.code-cop.org/c64/ | 615 character sets |
| **Style64** | style64.org/c64-truetype | TrueType versions of C64 fonts |
| **CSDb** | csdb.dk | Custom charsets from demo scene |

## Music / SID Files

### Primary Archives

| Source | URL | Content |
|--------|-----|---------|
| **HVSC** | hvsc.c64.org | 50,000+ SID files |
| **DeepSID** | deepsid.chordian.net | Web-based HVSC browser |
| **CSDb** | csdb.dk | Contemporary SID compositions |
| **TND Collection** | tnd64.unikat.sk | Richard Bayliss compositions (free with credit) |

### Commercial Licensing

For commercial use, contact **C64Audio** (c64audio.com) - they represent many classic composers.

## Sound Effects

| Source | URL | License |
|--------|-----|---------|
| **Freesound.org** | freesound.org/search/?q=8-bit | Various CC licenses |
| **OpenGameArt** | opengameart.org | Mostly CC0, CC-BY |
| **Kenney.nl** | kenney.nl/assets?q=audio | CC0 (Public Domain) |
| **itch.io** | itch.io/game-assets/tag-sound-effects/tag-retro | Various |

---

# Code Libraries

## Assembly Libraries

| Library | URL | Description |
|---------|-----|-------------|
| **c64lib** | c64lib.github.io | Modern macro library for Kick Assembler |
| **Codebase64** | codebase64.org | Comprehensive wiki with tutorials and routines |

## C Compilers & Libraries

| Compiler | URL | Description |
|----------|-----|-------------|
| **Oscar64** | github.com/drmortalwombat/oscar64 | Modern C99/C++ compiler (recommended) |
| **cc65** | cc65.github.io | Established C cross-compiler |

## Ultimate II+ / Ultimate 64 Libraries

| Library | URL | Description |
|---------|-----|-------------|
| **ultimateii-dos-lib** | github.com/xlar54/ultimateii-dos-lib | cc65 library for Ultimate II+ |

## Sprite Multiplexer Implementations

| Implementation | URL | Notes |
|----------------|-----|-------|
| **Cadaver's Multiplexer** | cadaver.github.io/rants/sprite.html | Classic reference implementation |
| **C64 Multiplexer C LIB** | github.com/Fabrizio-Caruso/C64_Multiplexer_C_LIB | C-callable, up to 36 sprites |

---

# Quick Reference

## Register Addresses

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

## Summary Table

| Constraint | Original C64 | C64 Ultimate |
|------------|--------------|--------------|
| RAM | 64KB | 16MB REU (256x) |
| CPU Speed | 1MHz | Up to 48MHz (48x) |
| Storage Speed | ~400 bytes/s | ~1MB/s DMA |
| Audio Samples | Eats CPU | Zero CPU (Ultimate Audio) |
| SID Voices | 3 | 24+ (8 SIDs) |

## Development Tools

### Recommended Toolchain

- **Assembler**: Kick Assembler, ACME, 64tass
- **C Compiler**: Oscar64
- **Graphics**: SpritePad, CharPad, Multipaint
- **Music**: GoatTracker, Cheesecutter
- **Emulation**: VICE (with REU support)
- **Real Hardware Testing**: Essential for timing-critical effects

### Build Commands

```bash
# Assembly (ACME)
acme -f cbm -o output.prg input.asm

# Assembly (64tass)
64tass --cbm-prg -o output.prg input.asm

# C (Oscar64)
oscar64 -O2 -o output.prg input.c

# C with REU support
oscar64 -O2 -tm=reu -o output.prg input.c
```

---

*This document combines all C64 Ultimate development references into a single comprehensive guide.*
