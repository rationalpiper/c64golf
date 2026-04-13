# C64 Demoscene Programming Techniques Reference

A comprehensive technical reference for demo programming techniques on the Commodore 64.

---

## Table of Contents

1. [Foundational Concepts](#foundational-concepts)
2. [Graphics Modes and Enhancements](#graphics-modes-and-enhancements)
3. [Sprite Techniques](#sprite-techniques)
4. [Border Effects](#border-effects)
5. [Scrolling Techniques](#scrolling-techniques)
6. [Raster Effects](#raster-effects)
7. [Timing and Interrupts](#timing-and-interrupts)
8. [Audio Techniques](#audio-techniques)
9. [Memory and Optimization](#memory-and-optimization)

---

## Foundational Concepts

### VIC-II Chip Overview

The MOS 6567/6569 VIC-II is the C64's video chip and is central to all demo effects.

**Key Registers:**
- `$D011` - Screen control register 1 (YSCROLL, display enable, bitmap mode, extended color, 25/24 rows)
- `$D012` - Raster line counter (read current line, write to set IRQ trigger)
- `$D016` - Screen control register 2 (XSCROLL, multicolor, 40/38 columns)
- `$D018` - Memory setup (screen RAM and charset/bitmap location)
- `$D020` - Border color
- `$D021` - Background color 0

**Timing Constants (PAL):**
- 63 CPU cycles per raster line
- 312 raster lines per frame (lines 0-311)
- ~985,248 Hz CPU clock
- 50 Hz frame rate
- Bad lines: ~23 cycles available (VIC steals ~40 cycles)

**Timing Constants (NTSC):**
- 65 CPU cycles per raster line
- 263 raster lines per frame
- ~1,022,727 Hz CPU clock
- 60 Hz frame rate

### Bad Lines

Bad lines occur every 8 raster lines when the VIC-II fetches character data. During a bad line, the CPU only has ~23 cycles instead of 63.

**Bad Line Condition:**
```
(RASTER & 7) == (YSCROLL & 7)
```

Bad lines can be suppressed or delayed by manipulating the YSCROLL bits of $D011, which enables techniques like FLD and VSP.

---

## Graphics Modes and Enhancements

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

**Variants:**
- **AFLI (Advanced FLI):** Hires bitmap + FLI (no color RAM needed)
- **IFLI (Interlaced FLI):** Two FLI images alternated each frame with 1-pixel X-scroll offset; creates illusion of higher resolution but flickers
- **UFLI (Underlayed FLI):** Uses sprites under the bitmap for additional colors
- **NUFLI:** Combination of AFLI, FLI, and sprite underlays; highest color fidelity without flicker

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

---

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

**Ocean Algorithm:**
A continuous insertion sort that maintains sorted order incrementally each frame, avoiding full re-sort.

### Sprite Stretching

Sprites can be vertically "stretched" by manipulating the Y-expansion register ($D017).

**Technique:**
1. Set sprite Y-expand bit
2. On each raster line, clear and re-set the Y-expand bit
3. VIC thinks it's still on the first line of the expanded sprite
4. Sprite data repeats, effectively stretching the sprite

**Uses:**
- Sine wave effects on sprites
- Variable-height sprites
- DYSP (Different Y Sprite Position) scrollers

### Sprite Crunching

A VIC-II bug where toggling Y-expansion at specific cycles causes the sprite's internal line counter to behave abnormally.

**Effects:**
- Sprite can be shrunk (skipping lines)
- Sprite can display more than 21 lines
- Specific crunch positions produce predictable offsets

**Crunch Table (position â†’ offset added):**
The internal counter advances by values other than 3, allowing:
- Shrinking: offsets > 3 skip lines
- Stretching: offsets < 3 repeat lines
- Triple-height sprites possible without per-line register updates

**Used In:**
- NUFLI (for sprite layer coverage)
- Advanced demo effects (MISC - Massively Interleaved Sprite Crunch)

---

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

**Garbage Byte:**
- In the opened border, VIC reads from the last byte of the video bank ($3FFF by default)
- This creates a repeating pattern in the border
- Set $3FFF to 0 for black, or use it for simple graphics

### Opening the Side Borders

More difficult than vertical borders; requires cycle-exact timing on every raster line.

**Technique:**
1. At the exact cycle where VIC checks for border start, switch from 40 to 38 columns
2. VIC misses the border trigger
3. Must be done on every single raster line

**Challenges:**
- Timing must be cycle-exact (1 cycle off = failure)
- Bad lines complicate timing (only ~23 cycles available)
- Sprites steal cycles, affecting timing
- Usually combined with stable raster techniques

**Bad Line Workaround:**
- Skip opening borders on bad lines (every 8th line)
- Or use fewer than 6 sprites to have enough cycles
- Or suppress bad lines entirely

### Full Border Opening

Combine both techniques for sprites/graphics in all border areas.

---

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

**Sprite-Based Approach:**
1. Render text characters into sprite definitions
2. Use multiplexed sprites for each character
3. Move sprites to any Y position
4. More flexible but sprite-limited

### DYSP (Different Y Sprite Positions)

Similar to DYCP but using sprites, allowing pixel-perfect positioning.

**Technique:**
- Use sprite stretching to position sprite content at any Y
- Pre-shift font data into sprite definitions
- Combine with sprite multiplexing for longer scrollers

### DXYCP/DXYSP

Full X and Y independent positioning for each character, achieved through:
- Pre-shifted font data (8 X-shift versions)
- Character or sprite Y-positioning
- Combined X hardware scroll + character shifts

### VSP (Variable Screen Position)

Shifts the entire screen horizontally by manipulating bad line timing.

**Technique:**
1. Create a bad line condition at a specific horizontal position
2. This delays the VIC's character fetch
3. Screen appears shifted horizontally by 0-7 characters

**The VSP Bug:**
- On some VIC-II revisions, VSP can corrupt RAM
- Caused by DRAM refresh timing issues
- Affects ~5-10% of C64s
- Workarounds exist (Safe VSP by LFT)

### Tech-Tech Effect

Per-line horizontal scrolling creating wave/wobble effects.

**Implementation:**
1. Set up stable raster timing
2. On each raster line, modify XSCROLL ($D016 bits 0-2)
3. Values from a sine table create smooth waves

**Variations:**
- Single wave (simple sine)
- Multiple overlapping waves
- Animated waves (shift table offset each frame)

### Line Cruncher

Allows vertical scrolling faster than 8 pixels per frame by "crunching" (skipping) character rows.

**Technique:**
1. Manipulate YSCROLL during display
2. Skip bad lines to "crunch" rows
3. Screen appears to jump up

**AGSP (Any Given Screen Position):**
Combines VSP (horizontal) and Line Cruncher (vertical) for full-screen positioning without moving memory.

---

## Raster Effects

### Raster Bars

Horizontal color bars created by changing color registers each raster line.

**Basic Implementation:**
```assembly
; In IRQ handler
    LDX #0
loop:
    LDA color_table,X
wait:
    CPX $D012
    BNE wait
    STA $D020
    STA $D021
    INX
    CPX #8
    BNE loop
```

**For Cycle-Exact Bars:**
- Use timed loops (63 cycles per line on PAL)
- Account for branch timing
- Handle bad lines (only 23 cycles)

### Color Washing/Cycling

Animate colors by rotating values in color tables or color RAM.

**Types:**
- Palette cycling (shift color indices)
- Color RAM animation
- Combined with raster bars

### Split-Screen Effects

Different graphics modes or colors in different screen regions.

**Implementation:**
1. Set up IRQ at boundary raster line
2. In handler, change VIC registers
3. Set up next IRQ for the next boundary

**Example Uses:**
- Text area + bitmap area
- Different background colors
- Status bar with different charset

---

## Timing and Interrupts

### Raster Interrupts

**Setup:**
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

**IRQ Handler:**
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

### NMI Usage

Non-Maskable Interrupts can be used for:
- Sample playback (timer-triggered)
- Stable timing (CIA timer NMI)
- Disable Restore key crashes

---

## Audio Techniques

### SID Chip Overview

The MOS 6581/8580 SID provides:
- 3 oscillators with 4 waveforms each (triangle, sawtooth, pulse, noise)
- ADSR envelope per voice
- Ring modulation and sync
- Programmable filter

### Sample Playback Methods

**$D418 Volume Register Method:**
- Write 4-bit samples directly to volume register
- Works well on 6581, poorly on 8580
- ~8KHz typical sample rate
- ~20% CPU at 8KHz

**Pulse Width Modulation:**
- Use pulse wave width for 8-bit samples
- Better on 8580
- Requires careful voice setup

**Combined Waveform Method:**
- Switch between waveforms to create sample output
- Works on both SID versions

**Timing Requirements:**
```
Sample Rate    Cycles Available    CPU Load (1MHz)
8 KHz          ~123 cycles        ~20%
11 KHz         ~90 cycles         ~30%
22 KHz         ~45 cycles         ~60%
```

### Digi + Music

Combining sample playback with SID music:
- Use CIA timer for sample playback interrupts
- Raster IRQ for music player calls
- Careful timing to avoid conflicts

---

## Memory and Optimization

### Memory Map Considerations

**VIC Bank Selection ($DD00):**
- Bank 0: $0000-$3FFF (default)
- Bank 1: $4000-$7FFF
- Bank 2: $8000-$BFFF
- Bank 3: $C000-$FFFF

**Character ROM Visibility:**
- Banks 0 and 2 have character ROM at $1000-$1FFF equivalent
- Banks 1 and 3 are full RAM

### Typical Demo Memory Layout

```
$0000-$00FF  Zero page (fast access)
$0100-$01FF  Stack
$0200-$03FF  System variables (can be reclaimed)
$0400-$07FF  Default screen RAM
$0800-$0FFF  BASIC program area (reclaim for demo)
$1000-$1FFF  Often charset location
$2000-$3FFF  Bitmap / sprite data
$4000-$7FFF  VIC Bank 1 (common demo location)
$8000-$BFFF  VIC Bank 2
$C000-$CFFF  Available RAM
$D000-$DFFF  I/O (visible when I/O mapped in)
$E000-$FFFF  KERNAL ROM area (can be RAM)
```

### Code Optimization Techniques

**Unrolled Loops:**
- Eliminate loop overhead for time-critical code
- Trade memory for speed

**Self-Modifying Code:**
- Modify instruction operands at runtime
- Faster than indirect addressing

**Page Alignment:**
- Align tables to page boundaries
- Eliminates page-crossing penalties

**Zero Page Usage:**
- 2-cycle savings on many instructions
- Critical for tight timing loops

### Precalculation

**Sine Tables:**
```assembly
; 256-byte sine table, values 0-255
sine_table:
    .byte 128, 131, 134, ...
```

**Multiply Tables:**
- Precalculate products for speed
- log/antilog tables for multiplication

**Effect-Specific Tables:**
- Color gradients
- Movement patterns
- Tech-tech wave data

---

## FLD (Flexible Line Distance)

Delays bad lines to move character rows down or create gaps.

**Technique:**
1. Before each potential bad line, set YSCROLL to avoid the bad line condition
2. Character row doesn't start; VIC outputs background
3. Can delay rows by any number of lines

**Code Pattern:**
```assembly
; Suppress bad lines by keeping YSCROLL != RASTER&7
fld_loop:
    LDA $D012
    AND #$07
    EOR #$07        ; Different from current line
    ORA #$18        ; Preserve other bits
    STA $D011
    ; Wait for next line...
    DEX
    BNE fld_loop
```

**Uses:**
- Scroll screen content up/down smoothly
- Create visual gaps
- Venetian blind effects
- Logo bouncing

---

## FPP/FPD (Flexible Pixel Positioning)

Per-line vertical positioning using FLD + Line Crunch combination.

**Principle:**
- FLD skips lines (moves content down)
- Line crunch compresses lines (moves content up)
- Combined: pixel-accurate vertical positioning per character row

**Effects Possible:**
- X-rotation of logos
- Barrel distortion
- Smooth vertical waving
- Per-line stretching/compression

---

## Plasma Effect

Classic demo effect creating animated color patterns.

**Character Mode Implementation:**
1. Create gradient characters (smooth shading tiles)
2. Calculate plasma value for each cell: `value = sin(x*freq1 + t1) + sin(y*freq2 + t2) + ...`
3. Use value to select character and/or color
4. Animate by incrementing time variables

**Optimization:**
```assembly
; Precalculate X and Y components separately
for x = 0 to 39:
    sinx[x] = sin[ptr1 + x*4] + sin[ptr2 + x*7]
for y = 0 to 24:
    siny[y] = sin[ptr3 + y*5] + sin[ptr4 + y*3]
    
; Combine for each cell
for y = 0 to 24:
    for x = 0 to 39:
        screen[y*40+x] = (sinx[x] + siny[y]) / 8 + base_char
```

**Character Set:**
- 32 gradient characters typically
- Dithering patterns for smooth color transitions

---

## Summary: Effect Difficulty Levels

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

## Key Resources

**Documentation:**
- "The MOS 6567/6569 Video Controller (VIC-II)" by Christian Bauer
- Codebase64 wiki (codebase64.org)
- C64-Wiki (c64-wiki.com)

**Tools:**
- VICE emulator (with debug features)
- Kick Assembler, ACME, 64tass
- SpritePad, CharPad
- GoatTracker, Cheesecutter (music)

**Community:**
- CSDb (Commodore Scene Database)
- Lemon64 forums
- Various demo group websites

---

*This document compiled as a reference for C64 demo programming techniques.*
*Last updated: December 2024*
