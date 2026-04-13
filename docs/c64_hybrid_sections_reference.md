# C64 Ultimate Hybrid Sections Reference

## Purpose

This document fills a gap in our existing documentation. Previous references describe a binary choice between **full gameplay** (standard graphics, responsive controls) and **full cutscenes** (demo effects, no interactivity). 

However, there exists a valuable middle ground: **hybrid sections** where players maintain limited interactivity while experiencing demo-quality visual effects. This document catalogs these patterns for use during game development.

---

## The Interactivity Spectrum

Rather than a binary gameplay/cutscene toggle, consider a spectrum:

```
FULL GAMEPLAY â†â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â€•â†’ FULL CUTSCENE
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

---

## The Core Constraint: CPU Cycles

Why can't we have full demo effects with full gameplay? **Cycles per frame.**

### PAL Timing Budget (per frame)

```
Total cycles per frame:     ~19,656 (63 cycles Ã— 312 lines)
Minus vertical blank:       ~1,200 available outside display
Minus bad lines (25):       ~1,000 stolen by VIC-II
â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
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

---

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

### With Light Gameplay (Movement + Simple Collision)

| Effect | Compatible | Notes |
|--------|------------|-------|
| Raster bars | âœ… Yes | Still minimal overhead |
| Color cycling | âœ… Yes | No conflict |
| Top/bottom border open | âœ… Yes | Timing still achievable |
| Hardware scroll | âœ… Yes | Standard technique |
| Sprite multiplexing (8-12) | âš ï¸ Partial | Reduced sprite count |
| Split-screen effects | âš ï¸ Partial | Effect zone reduced |
| Plasma | âŒ No | Not enough cycles |
| DYCP | âŒ No | Calculation overhead |
| FLI | âŒ No | Incompatible |

---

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

**Implementation:**

```asm
; IRQ chain for split-screen hybrid
setup_hybrid:
    sei
    lda #<effect_irq
    sta $0314
    lda #>effect_irq
    sta $0315
    lda #50             ; Start effect zone at line 50
    sta $D012
    lda $D011
    and #$7F
    sta $D011
    lda #$01
    sta $D01A           ; Enable raster IRQ
    cli
    rts

effect_irq:
    pha
    txa
    pha
    tya
    pha
    
    lda #$01
    sta $D019           ; Acknowledge
    
    ; === EFFECT CODE HERE ===
    ; (raster bars, plasma colors, etc.)
    jsr run_effect_zone
    
    ; Set up next IRQ for gameplay zone
    lda #150
    sta $D012
    lda #<gameplay_irq
    sta $0314
    lda #>gameplay_irq
    sta $0315
    
    pla
    tay
    pla
    tax
    pla
    rti

gameplay_irq:
    pha
    lda #$01
    sta $D019
    
    ; Switch to standard graphics mode if needed
    ; (effect zone might use different mode)
    
    ; Set up for next frame
    lda #50
    sta $D012
    lda #<effect_irq
    sta $0314
    lda #>effect_irq
    sta $0315
    
    pla
    rti
```

**Use Cases:**
- Story text scroller above, character walks below
- Plasma sky/background, simple platforming below
- Animated logo/title above, menu selection below

---

### Pattern 2: Cinematic Corridor

**Concept:** Player walks through a visually spectacular area with no gameplay challenges. Movement is the only interaction.

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚  ~~~~~ Plasma effect background ~~~~â”‚
â”‚  ~~~~~                         ~~~~~â”‚
â”‚                                     â”‚
â”‚  Â» DYCP: "The temple awakens..."   â”‚
â”‚                                     â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚  â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“ â”‚
â”‚  â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘â–‘ â”‚
â”‚            ðŸš¶ â†’                     â”‚  â† Player (joystick only)
â”‚  â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“â–“ â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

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
â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
Total gameplay:         ~200 cycles (~1% of frame)
Remaining for effects:  ~17,300 cycles (99%)
```

**Triggering Context:**
- After defeating boss, walking to next area
- Entering sacred/special location
- Dream sequences
- Memory/flashback transitions
- "Approaching the final battle" moments

---

### Pattern 3: Effect Overlay

**Concept:** Simple raster effects applied across the entire screen during gameplay. Effects enhance atmosphere without blocking gameplay.

**Compatible Effects:**
- Raster color bars (background/border pulsing)
- Color RAM washing/cycling
- Screen flash/fade
- Simple waveform on border color

```
Normal gameplay screen, but:
- Border pulses red when health is low
- Background color cycles through underwater palette
- Screen edges have gradient raster bars
- "Power-up active" causes rainbow border effect
```

**Implementation:**

```asm
; Simple raster bar overlay during gameplay
; Called from main game loop, not IRQ
overlay_effect:
    ldx #0
.color_loop:
    lda $D012
.wait:
    cmp $D012
    beq .wait           ; Wait for line change
    lda raster_colors,x
    sta $D020           ; Border color
    inx
    cpx #8              ; 8 color bars
    bne .color_loop
    rts

raster_colors:
    !byte 0, 11, 12, 15, 12, 11, 0, 0
```

**Use Cases:**
- Environmental effects (underwater shimmer, lava heat)
- Status indicators (low health, power-up active)
- Atmospheric enhancement (spooky areas, magical zones)
- Boss proximity warning

---

### Pattern 4: Window Mode

**Concept:** Game plays in a smaller viewport, with demo effects filling the border/frame area.

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ â•”â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•—  â”‚
â”‚ â•‘                               â•‘  â”‚
â”‚ â•‘     GAMEPLAY VIEWPORT         â•‘  â”‚  â† 24Ã—15 chars (reduced)
â”‚ â•‘     (Full game logic)         â•‘  â”‚
â”‚ â•‘                               â•‘  â”‚
â”‚ â•šâ•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•  â”‚
â”‚                                     â”‚
â”‚  *** PLASMA OR RASTER EFFECTS ***  â”‚  â† Bottom 10 lines for effects
â”‚  *** IN EXPANDED BORDER AREA ***   â”‚
â”‚                                     â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

**Technique:**
1. Use 24-row mode ($D011 bit 3 = 0) for shorter display
2. Use 38-column mode ($D016 bit 3 = 0) for narrower display
3. Remaining border area available for effects
4. Top/bottom borders can be opened for sprite effects

**Use Cases:**
- Bonus rounds with spectacular framing
- Boss battles with effect-filled arena border
- Minigames with decorative surround
- "Intense" moments highlighted by effects

---

### Pattern 5: Alternating Frame Budget

**Concept:** Dedicate alternate frames to different tasks. Even frames: gameplay update. Odd frames: effect update. Each runs at 25fps, appears smooth.

```
Frame 0: Full gameplay update, minimal effect
Frame 1: Minimal gameplay, full effect update
Frame 2: Full gameplay update, minimal effect
Frame 3: Minimal gameplay, full effect update
...
```

**Implementation:**

```asm
frame_counter: !byte 0

main_loop:
    jsr wait_vblank
    
    lda frame_counter
    and #$01
    bne .effect_frame
    
.gameplay_frame:
    jsr full_gameplay_update  ; AI, physics, collision
    jsr minimal_effect_update ; Just maintain display
    jmp .frame_done
    
.effect_frame:
    jsr minimal_gameplay_update ; Joystick, position only
    jsr full_effect_update      ; Plasma calc, DYCP plot
    
.frame_done:
    inc frame_counter
    jmp main_loop
```

**Considerations:**
- Input feels responsive (read every frame, act every other)
- Effects animate at 25fps (still smooth)
- Complex calculations split across frames
- Works well with turbo mode pre-calculation

**Use Cases:**
- Maximum effect quality during gameplay
- Complex effects that need >50% frame time
- When neither split-screen nor window mode fits

---

### Pattern 6: Turbo-Assisted Hybrid

**Concept:** Use Ultimate 64's 48MHz turbo mode during vblank to pre-calculate effect data, leaving full frame time for both effects and gameplay at 1MHz.

```
Timeline (per frame):
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚ VBLANK (~1200 cycles @ 1MHz = ~57,600 @ 48MHz)    â”‚
â”‚ â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â” â”‚
â”‚ â”‚ TURBO MODE (48MHz)                             â”‚ â”‚
â”‚ â”‚ - Calculate next frame's plasma values         â”‚ â”‚
â”‚ â”‚ - Update DYCP character positions              â”‚ â”‚
â”‚ â”‚ - Pre-compute sine table lookups               â”‚ â”‚
â”‚ â”‚ - Decompress next animation frame from REU     â”‚ â”‚
â”‚ â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜ â”‚
â”œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
â”‚ DISPLAY TIME (1MHz, ~17,500 cycles)               â”‚
â”‚ â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â” â”‚
â”‚ â”‚ NORMAL SPEED                                   â”‚ â”‚
â”‚ â”‚ - Raster IRQs write pre-calculated values      â”‚ â”‚
â”‚ â”‚ - Gameplay logic runs unimpeded                â”‚ â”‚
â”‚ â”‚ - No calculation during display = no conflict  â”‚ â”‚
â”‚ â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜ â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

**Implementation:**

```asm
main_loop:
    ; Wait for vblank start
    lda #251
.wait_vblank:
    cmp $D012
    bne .wait_vblank
    
    ; === TURBO MODE CALCULATIONS ===
    lda #$0F
    sta $D031           ; 48MHz!
    
    ; At 48MHz, we have ~57,600 effective cycles in vblank
    ; This is enough for heavy calculations
    
    jsr calculate_plasma_frame
    jsr update_dycp_positions
    jsr decompress_reu_data
    
    lda #$00
    sta $D031           ; Back to 1MHz before display
    
    ; === NORMAL SPEED GAMEPLAY ===
    ; Effects are now just "playback" of pre-calculated data
    ; Full CPU available for gameplay
    
    jsr read_joystick
    jsr update_player
    jsr run_enemy_ai
    jsr check_collisions
    jsr update_physics
    
    jmp main_loop
```

**What This Enables:**
- Plasma with full 40Ã—25 coverage + gameplay
- DYCP scroller + responsive controls
- Complex animated effects + enemy AI
- Essentially "free" effect calculations

**Limitations:**
- Ultimate 64 only (not 1541 Ultimate II+)
- Still can't do per-line effects (FLI, side borders)
- Vblank time is finite (~1200 cycles worth of turbo work)

---

### Pattern 7: REU-Streamed Animation Backdrop

**Concept:** Pre-render complex animations offline, store in REU, stream frame-by-frame as backdrop while gameplay occurs in foreground.

```
REU Banks 100-120: Pre-rendered plasma animation (200 frames)
REU Banks 121-140: Pre-rendered starfield animation (200 frames)
Each frame: 1000 bytes (screen RAM) + 1000 bytes (color RAM)

Per game frame:
1. DMA fetch next animation frame from REU (~2ms)
2. Display backdrop
3. Overlay gameplay sprites
4. Run game logic
```

**Memory Math:**
```
Animation frame: 2KB (screen + color)
200 frames: 400KB
At 25fps: 8 seconds of unique animation
Can loop seamlessly for infinite duration
```

**Use Cases:**
- Impressive backgrounds during boss fights
- Animated environments (flowing lava, stormy sky)
- "Living" levels with minimal CPU cost

---

## Hybrid Section Design Checklist

When designing a hybrid section, answer these questions:

### 1. What's the minimum gameplay needed?
- [ ] Movement only (corridor walk)
- [ ] Movement + single action (press button to continue)
- [ ] Movement + simple obstacle avoidance
- [ ] Light combat (single enemy type)

### 2. What effects create the desired impact?
- [ ] Raster bars (atmosphere, pulsing)
- [ ] Color cycling (underwater, magical)
- [ ] Split-screen demo effect (story emphasis)
- [ ] Plasma/starfield background
- [ ] DYCP text scroller (narrative)
- [ ] Sprite multiplexing (particle effects)

### 3. Which pattern fits best?
- [ ] Split-screen (effects top, gameplay bottom)
- [ ] Cinematic corridor (walk through spectacle)
- [ ] Effect overlay (enhance normal gameplay)
- [ ] Window mode (frame the action)
- [ ] Alternating frames (maximum both)
- [ ] Turbo-assisted (U64 only)
- [ ] REU-streamed backdrop

### 4. What's the trigger context?
- [ ] Story beat (entering new area, revelation)
- [ ] Achievement (boss defeated, level complete)
- [ ] Environmental (special location)
- [ ] Temporary state (power-up, transformation)

### 5. How does player exit?
- [ ] Reach location (walk to exit)
- [ ] Press button (skip/continue)
- [ ] Timer expires (auto-advance)
- [ ] Condition met (collect item)

---

## Memory Organization for Hybrid Sections

### Suggested REU Bank Allocation (Updated)

```
Banks 0-15   (1MB):   Game engine + hybrid section code
  0-7:                Core game engine
  8-11:               Hybrid section: corridor walk code + effects
  12-15:              Hybrid section: boss arena effects

Banks 16-47  (2MB):   Level data (unchanged)

Banks 48-79  (2MB):   Full cutscenes (unchanged)

Banks 80-95  (1MB):   Hybrid section assets
  80-83:              Pre-calculated plasma tables (multiple variants)
  84-87:              DYCP font data (pre-shifted)
  88-91:              Streamed animation frames
  92-95:              Effect-specific character sets

Banks 96-127 (2MB):   Sprite animations (unchanged)

Banks 128-191 (4MB):  Audio (unchanged)

Banks 192-255 (4MB):  FMV, expansion (unchanged)
```

### Hybrid Section Code Size Estimates

| Component | Size | Notes |
|-----------|------|-------|
| Split-screen IRQ handler | 512 bytes | Effect zone + gameplay zone |
| Plasma renderer (display only) | 1KB | Pre-calc in turbo/vblank |
| Plasma tables | 4KB | 4 Ã— 256-byte sine variants |
| DYCP display routine | 2KB | Character plotting |
| DYCP font (pre-shifted) | 8KB | 8 shift positions Ã— 1KB |
| Raster bar table + code | 512 bytes | Color values + timing |
| Simple gameplay (corridor) | 1KB | Joystick, sprite, bounds |

**Total for full hybrid section: ~17KB** (fits comfortably in single REU bank with room to spare)

---

## Code Templates

### Template: Minimal Hybrid Main Loop

```asm
; Hybrid section: Split-screen with simple gameplay
; Effect zone: lines 50-140 (plasma/raster)
; Gameplay zone: lines 140-240 (player walks)

hybrid_main:
    jsr init_hybrid_irq
    jsr init_player_corridor
    
.loop:
    jsr wait_vblank
    
    ; Turbo mode pre-calculation (U64)
    lda #$0F
    sta $D031
    jsr precalc_effect_frame
    lda #$00
    sta $D031
    
    ; Gameplay (runs during display, outside effect IRQ)
    jsr read_joystick_simple
    jsr update_player_position
    jsr check_corridor_exit
    bcc .loop               ; Continue if not at exit
    
    ; Exit hybrid section
    jsr cleanup_hybrid_irq
    rts
    
read_joystick_simple:
    lda $DC00               ; Joystick port 2
    lsr                     ; Up
    lsr                     ; Down  
    lsr                     ; Left
    bcs .no_left
    dec player_x
.no_left:
    lsr                     ; Right
    bcs .no_right
    inc player_x
.no_right:
    rts
    
update_player_position:
    ; Bounds check
    lda player_x
    cmp #24
    bcs .not_left_edge
    lda #24
.not_left_edge:
    cmp #230
    bcc .not_right_edge
    lda #230
.not_right_edge:
    sta player_x
    sta $D000               ; Sprite 0 X
    rts
    
check_corridor_exit:
    lda player_x
    cmp #220                ; Exit threshold
    rts                     ; Carry set if >= 220 (exit)
```

### Template: Effect Zone IRQ

```asm
; Raster IRQ for effect zone (lines 50-140)
effect_zone_irq:
    pha
    txa
    pha
    
    lda #$01
    sta $D019               ; Acknowledge IRQ
    
    ; Simple raster bars
    ldx #0
.bar_loop:
    lda effect_colors,x
.wait_line:
    cpx $D012
    bne .wait_line
    sta $D021               ; Background color
    inx
    cpx #16                 ; 16 color bars
    bne .bar_loop
    
    ; Set up gameplay zone IRQ
    lda #140
    sta $D012
    lda #<gameplay_zone_irq
    sta $0314
    lda #>gameplay_zone_irq
    sta $0315
    
    pla
    tax
    pla
    rti

gameplay_zone_irq:
    pha
    lda #$01
    sta $D019
    
    ; Reset for next frame
    lda #50
    sta $D012
    lda #<effect_zone_irq
    sta $0314
    lda #>effect_zone_irq
    sta $0315
    
    ; Standard background for gameplay zone
    lda #0
    sta $D021
    
    pla
    rti

effect_colors:
    !byte 0, 6, 14, 3, 14, 6, 0, 0
    !byte 0, 9, 8, 7, 8, 9, 0, 0
```

---

## Integration with Game Design

### Narrative Pacing

Hybrid sections serve as **pacing tools**:

```
INTENSE GAMEPLAY â†’ HYBRID CORRIDOR â†’ STORY CUTSCENE â†’ HYBRID ARENA â†’ BOSS FIGHT
                   (decompress)      (exposition)     (build tension)
```

They provide visual reward and breathing room without fully stopping gameplay.

### Suggested Game Moments for Hybrid Sections

| Game Moment | Hybrid Pattern | Effect | Duration |
|-------------|---------------|--------|----------|
| Entering dungeon | Corridor walk | Raster bars, foreboding colors | 5-10 sec |
| Power-up acquired | Effect overlay | Rainbow border, screen flash | 3-5 sec |
| Approaching boss | Corridor walk | Plasma sky, DYCP warning text | 10-15 sec |
| Boss arena | Window mode | Effects in border during fight | Entire fight |
| Victory lap | Corridor walk | Celebration plasma, fireworks | 10-20 sec |
| Dream sequence | Split-screen | Plasma above, floating player below | 30-60 sec |
| Memory flashback | Alternating frames | Sepia effect + past-tense gameplay | Variable |

---

## Testing Hybrid Sections

### Cycle Counting

Use VICE's built-in cycle counter to verify timing:
1. Enable cycle display in monitor
2. Set breakpoint at effect start
3. Set breakpoint at effect end
4. Verify total cycles fit within budget

### Visual Verification

- Check for raster tearing (effect/gameplay boundary)
- Verify no flicker or jitter
- Confirm sprite priority correct across zones
- Test on both PAL and NTSC timing

### Gameplay Feel

- Input responsiveness must remain acceptable
- Player should feel "in control" even with limited actions
- Exit conditions must be clear

---

## Summary

Hybrid sections bridge the gap between full gameplay and full cutscenes, enabling:

- **Visual spectacle** without sacrificing player agency
- **Pacing control** through interactive-yet-guided moments  
- **Emotional impact** of demo effects during gameplay
- **Smooth transitions** instead of jarring mode switches

By understanding CPU cycle budgets, using split-screen techniques, and leveraging Ultimate 64's turbo mode, we can create game moments that combine the best of both worlds.

**The key insight:** Simple gameplay (movement, bounds checking) costs almost nothing. This leaves room for significant visual effects, especially when using:
- Split-screen zoning
- Turbo-mode pre-calculation
- REU-streamed pre-rendered content
- Effect overlays that enhance rather than dominate

---

*Document created for C64 Ultimate game development project*
*Complements: c64_ultimate_reference.md, c64_demo_techniques_reference.md*
*Last updated: December 2024*
