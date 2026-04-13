# C64 Golf — Golfer Animation Pipeline

*Technical design document covering the creation, storage, and rendering of the golfer sprite animation.*

**Created:** April 2026  
**Status:** Design Phase

---

## Overview

The golfer is the most-watched element in the game. Every shot begins and ends with the player watching the swing animation — it must look fluid, believable, and technically impressive. This document covers the complete pipeline from source animation to C64 display, and the runtime rendering architecture.

The Carver brothers' rotoscoping technique for the original Leaderboard (1986) remains the gold standard for this kind of animation. We use the same principle — trace motion capture data frame by frame — but with modern tools that compress weeks of work into an afternoon.

---

## Animation Specification

| Parameter | Value | Notes |
|---|---|---|
| Frame rate | 25fps | Exact PAL divisor (50Hz ÷ 2 = 25fps, zero approximation) |
| Swing duration | 1.6 seconds | Feels natural; gives player time to read the motion |
| Total frames | 40 | 25fps × 1.6 seconds |
| Sprites per frame | 6 | 2 per color layer (upper + lower body), 3 color layers |
| Sprite size | 24×21 pixels | Standard C64 hardware sprite |
| Sprite mode | Hi-res single color | No multicolor — sharper edges at small size |
| Bytes per frame | 378 bytes | 6 × 63 bytes |
| Total animation storage | ~15.1KB | 40 frames × 378 bytes |

---

## Why 25fps

The PAL VIC-II refreshes at exactly 50Hz. Showing each animation frame for exactly 2 display refreshes gives:

```
50Hz ÷ 2 refreshes = 25fps exactly
```

No alternating patterns, no timing approximations, no counters. Every frame advances on every second VIC refresh. 25fps also matches PAL television's native frame rate, making Mixamo footage rendered at 25fps a perfect direct source.

Compare to Leaderboard's original animation:
- Leaderboard: sampled every 4th frame from ~25fps video ≈ 12–13 stored frames, displayed at ~12fps
- Our game: sampled every other frame from 50fps render = 40 stored frames, displayed at 25fps

The result is approximately **twice the animation smoothness** of Leaderboard's golfer.

---

## Phase 1: Source Animation — Mixamo

### Why Mixamo

Adobe Mixamo provides professional motion-capture animations free with an Adobe ID. The animations were created using real mocap data and polished by keyframe animators. This gives us genuine human motion quality — the same reason Leaderboard's rotoscoped golfer looked so much better than hand-animated alternatives.

Critically, Mixamo's character and animation data is licensed for use in personal and commercial projects when incorporated into a finished product. The resulting pixel art sprites are our own original work.

### Workflow

1. Sign in at **mixamo.com** with a free Adobe ID
2. Select a neutral human character (proportions are all that matter — the visual design comes from the pixel art step)
3. Search for golf swing animation — a standard driver swing is available in the library
4. Configure the animation:
   - **Frame rate:** 25fps
   - **Trim:** capture only the swing sequence, not idle before/after
   - **In-place:** enabled (no root motion translation)
5. Position the camera:
   - Slightly behind and above the golfer
   - Facing direction: slightly to the right of the golfer (matching Leaderboard's perspective)
   - Camera angle matches the 3D perspective of the course view — golfer appears at ground level, lower-left area of the display
6. Download as **FBX** format

---

## Phase 2: Frame Extraction — Blender

### Setup

- Import the FBX into Blender
- Place an **orthographic camera** at the exact position set in Mixamo
- Orthographic projection is critical — prevents perspective distortion as the golfer's arms extend forward during the swing
- Frame the shot so the golfer fills the sprite area with a small margin

### Character Proportion Adjustment

Before rendering, adjust the character proportions slightly for readability at C64 sprite scale:

- Torso width: +10%
- Head size: +5%
- Club: made slightly thicker

Realistic human proportions at 24×21 pixels look spindly and are hard to read. The Carvers made the same adjustment. The modified proportions are imperceptible at game scale — they just make the sprite clearer.

### Rendering

- **Output resolution:** exactly 24×21 pixels per frame
- **Background:** pure black (transparent — will be keyed out)
- **Lighting:** flat/ambient only — no specular, no shadows
  - The golfer is a flat sprite; lighting must come from the pixel art, not the render
- **Frame range:** all 40 frames (0–39 at 25fps = frames covering 0.0–1.56 seconds)
- **Output format:** PNG sequence, one file per frame

This produces 40 PNG files at 24×21 pixels each:
```
frame_000.png
frame_001.png
...
frame_039.png
```

---

## Phase 3: Pixel Art Conversion — Aseprite

### Import

- Import the 40 PNG frames into Aseprite as an animation sequence
- Each frame is 24×21 pixels

### Color Reduction

The golfer uses 6 hardware sprites — 2 per color layer (upper body + lower body stacked vertically). This matches Leaderboard's proven 6-sprite approach: the golfer figure is ~24×42 pixels tall, requiring two vertically-stacked 24×21 sprites per color layer for full coverage. The pixel art must be reduced to exactly 3 colors plus transparent:

| Sprites | Body Region | C64 Color | Coverage |
|---|---|---|---|
| Sprites 0–1 | Shirt, hat, face | White (or light color) | Upper + lower body |
| Sprites 2–3 | Trousers, shoes | Brown (or dark color) | Upper + lower body |
| Sprites 4–5 | Arms, club | Black | Upper + lower body |

Process:
1. Reduce the render to 3 colors using indexed color mode
2. Manually paint corrections frame by frame — the automated reduction will have artifacts at this resolution that need hand-fixing
3. For each frame, create 3 separate color layers, each split into upper and lower halves (6 sprite masks total per frame)
4. Each layer must contain only the pixels for that color — no pixel can appear in more than one color layer

### Clean-Up Guidelines

- No anti-aliasing — all pixel edges must be hard
- No isolated single pixels — minimum connected area of 2 pixels for readability
- Silhouette is more important than internal detail — the outline of the swing arc is what conveys the motion
- Club head must be visible throughout the swing — it is the focal point of the animation
- Ensure the transition from backswing peak to impact is smooth — this is the most-watched moment

---

## Phase 4: Sprite Export — SpritePad

### From Aseprite to SpritePad

- Export each of the 6 sprite layer sequences from Aseprite as binary data (3 color layers × 2 vertical halves)
- Import into SpritePad
- Pack all 40 frames × 6 sprites = 240 sprite definitions into a single SpritePad project
- Export as C64 binary sprite data: `golfer_sprites.bin`

### Memory Layout

The exported binary contains 240 sprite definitions, each 63 bytes:

```
Offset 0x0000: Frame 0, Sprite 0 (shirt/hat upper)
Offset 0x003F: Frame 0, Sprite 1 (shirt/hat lower)
Offset 0x007E: Frame 0, Sprite 2 (trousers upper)
Offset 0x00BD: Frame 0, Sprite 3 (trousers lower)
Offset 0x00FC: Frame 0, Sprite 4 (arms/club upper)
Offset 0x013B: Frame 0, Sprite 5 (arms/club lower)
Offset 0x017A: Frame 1, Sprite 0
...
Offset 0x3A62: Frame 39, Sprite 5  (final frame)

Total: 240 × 63 = 15,120 bytes
```

---

## Phase 5: REU Storage

The golfer sprite binary is stored in the REU:

```
REU Banks 80–81 (approx.)
  golfer_sprites.bin   15,120 bytes
  golfer_idle.bin      ~400 bytes  (a few static standing frames)
```

At hole load time, the relevant animation set is DMA-fetched into C64 RAM. At ~1MB/second REU transfer rate, 15.1KB loads in approximately 15 milliseconds — effectively instant.

```asm
; Fetch golfer sprites from REU into sprite data area
; REU source address: GOLFER_REU_ADDR
; C64 destination:    SPRITE_DATA_BASE ($3000 or wherever)
; Length:             15120 bytes

lda #<SPRITE_DATA_BASE
sta $DF02
lda #>SPRITE_DATA_BASE
sta $DF03
; ... set REU address and length ...
lda #$91       ; FETCH command
sta $DF01
```

---

## Phase 6: Runtime Rendering

### The Bake / Restore Pattern

The golfer only exists as **active sprites during the swing animation**. Before the swing and after the ball is in flight, the golfer is **baked into the AFLI bitmap** and the sprite slots are freed for other gameplay elements.

```
AIMING PHASE:
  Golfer at address position → baked into bitmap
  Sprites freed for other gameplay elements (flag, cursor, wind indicator, power meter)
  Flag sprite animated separately (1 sprite)

SWING PHASE triggered:
  1. Erase golfer from bitmap (DMA-restore clean background from REU)
  2. Enable 6 golfer sprites at current position
  3. Begin animation loop

SWING ANIMATION LOOP (40 frames at 25fps):
  Two sub-phases:

  PRE-CONTACT (frames 0–~20):
    6 golfer sprites active, ball baked in bitmap, 2 free sprites
    Each PAL frame (50Hz):
      refresh_counter++
      if (refresh_counter >= 2):
        refresh_counter = 0
        frame_index++
        update_sprite_pointers()   // point to next frame's 6 sprites
        update_sprite_positions()  // adjust for minor body translation

  POST-CONTACT (frames ~20–39):
    6 golfer sprites active, 1 ball sprite launched, 1 free sprite
    Ball sprite enabled at contact frame, begins flight arc
    Golfer continues follow-through animation

ANIMATION COMPLETE:
  1. Write final follow-through pose into bitmap (bake)
  2. Disable 6 golfer sprites
  3. Sprites freed for other gameplay elements
  4. Trigger ball flight phase (ball sprite continues, golfer baked)
```

### Sprite Pointer Updates

Six hardware sprites (sprites 0–5) are used for the golfer. Each frame, the sprite pointers at `$07F8-$07FD` (for sprites 0–5, if screen RAM is at $0400) are updated to point to the correct frame's data:

```c
// Frame advance — called every 2nd VIC refresh
void advance_golfer_frame(void) {
    uint8_t base = SPRITE_DATA_BASE >> 6;
    uint8_t frame_offset = current_frame * 6;  // 6 sprites per frame

    SPRITE_POINTERS[0] = base + frame_offset;      // shirt/hat upper
    SPRITE_POINTERS[1] = base + frame_offset + 1;  // shirt/hat lower
    SPRITE_POINTERS[2] = base + frame_offset + 2;  // trousers upper
    SPRITE_POINTERS[3] = base + frame_offset + 3;  // trousers lower
    SPRITE_POINTERS[4] = base + frame_offset + 4;  // arms/club upper
    SPRITE_POINTERS[5] = base + frame_offset + 5;  // arms/club lower

    current_frame++;
    if (current_frame >= 40) {
        animation_complete = true;
        current_frame = 39;  // hold final frame
    }
}
```

### Sprite Colors

The six golfer sprites use fixed colors set once at hole load time. Each pair (upper + lower) shares the same color:

```c
VIC.spr_color[0] = COLOR_WHITE;   // shirt / hat upper
VIC.spr_color[1] = COLOR_WHITE;   // shirt / hat lower
VIC.spr_color[2] = COLOR_BROWN;   // trousers upper
VIC.spr_color[3] = COLOR_BROWN;   // trousers lower
VIC.spr_color[4] = COLOR_BLACK;   // arms / club upper
VIC.spr_color[5] = COLOR_BLACK;   // arms / club lower
```

Sprite X-expansion is disabled — the golfer is displayed at native 24×21 pixel resolution per sprite. Two sprites stacked vertically give an effective ~24×42 pixel golfer figure. The golfer size relative to the screen has already been calibrated in the Blender render.

### Sprite Priority

Golfer sprites are set to appear **in front of** the AFLI bitmap background:

```c
VIC.spr_bg_prio = 0x00;  // all sprites in front of background
```

This ensures the golfer renders correctly over the ground polygon layer.

### Position on Screen

The golfer is positioned in the lower-center area of the screen, sitting on the ground polygon layer. The exact pixel position is fixed for all shots — the camera always faces the same way relative to the golfer. The course view changes, but the golfer's screen position is constant.

```c
// Golfer screen position (constant)
#define GOLFER_SCREEN_X  160   // center of screen
#define GOLFER_SCREEN_Y  148   // lower portion, on ground (upper row)
#define GOLFER_LOWER_Y   (GOLFER_SCREEN_Y + 21)  // lower row (stacked vertically)

// Sprites 0-1: Shirt/hat (upper + lower)
VIC.spr_pos[0].x = GOLFER_SCREEN_X;
VIC.spr_pos[0].y = GOLFER_SCREEN_Y;
VIC.spr_pos[1].x = GOLFER_SCREEN_X;
VIC.spr_pos[1].y = GOLFER_LOWER_Y;

// Sprites 2-3: Trousers (upper + lower)
VIC.spr_pos[2].x = GOLFER_SCREEN_X + TROUSERS_X_OFFSET;
VIC.spr_pos[2].y = GOLFER_SCREEN_Y + TROUSERS_Y_OFFSET;
VIC.spr_pos[3].x = GOLFER_SCREEN_X + TROUSERS_X_OFFSET;
VIC.spr_pos[3].y = GOLFER_LOWER_Y + TROUSERS_Y_OFFSET;

// Sprites 4-5: Arms/club (upper + lower)
VIC.spr_pos[4].x = GOLFER_SCREEN_X + ARMS_X_OFFSET;
VIC.spr_pos[4].y = GOLFER_SCREEN_Y + ARMS_Y_OFFSET;
VIC.spr_pos[5].x = GOLFER_SCREEN_X + ARMS_X_OFFSET;
VIC.spr_pos[5].y = GOLFER_LOWER_Y + ARMS_Y_OFFSET;
```

Minor inter-sprite offsets may shift slightly between frames (e.g., the club sprite moves relative to the body) — these per-frame adjustments are baked into a small offset table alongside the sprite data. Each pair of sprites (upper + lower) for a color layer maintains a fixed 21-pixel vertical gap.

---

## Phase 7: Idle / Standing Pose

When the golfer is baked into the bitmap during the aiming phase, a single static standing-at-address pose is used. This is drawn from the first frame of the swing animation (frame 0) rather than a separate set.

The bake process:
1. Read frame 0 sprite pixel data for all 6 sprites (3 color layers × 2 vertical halves)
2. Composite them into the AFLI bitmap at the golfer's screen position
3. Apply the correct per-raster-line colors to match the surrounding terrain

The baked golfer blends into the AFLI display with no visual distinction from an active sprite. This is visually indistinguishable from a live sprite to the player.

---

## Summary: Complete Golfer Data

| Item | Size | Location |
|---|---|---|
| 40-frame swing animation (6 sprites) | 15,120 bytes | REU Banks 80–81 |
| Static idle pose (frame 0 copy) | 378 bytes | C64 RAM (always loaded) |
| Per-frame sprite position offsets | ~160 bytes | C64 RAM (always loaded) |
| Animation state variables | ~10 bytes | C64 RAM zero page |

**Total REU footprint:** ~15.1KB — a negligible fraction of available storage.

---

## Pipeline Tool Summary

| Step | Tool | Cost |
|---|---|---|
| Source animation | Adobe Mixamo | Free (Adobe ID) |
| Frame extraction | Blender | Free |
| Pixel art conversion | Aseprite | ~$20 one-time |
| Sprite packing | SpritePad | Free |
| Runtime code | Oscar64 C | Free |

---

## Open Questions

1. **Club type variants:** Do different clubs (driver vs iron vs putter) use visually different swing animations, or is one swing animation reused for all? Different animations require separate Mixamo/Blender sessions and additional storage.

2. **Follow-through hold:** After frame 39, the golfer holds the follow-through pose briefly before the view transitions. How long is this hold? Long enough to feel satisfying, short enough not to feel slow.

3. **Bake background restoration:** The clean background behind the golfer's bitmap position must be stored in the REU. What area of the AFLI bitmap is reserved for this? Needs to cover the full extent of the golfer sprite composition (~48×63 pixels accounting for all 6 sprite positions across the ~24×42 pixel figure).

4. **Sprite overlap:** The 6 golfer sprites may overlap each other. Hardware sprite priority ($D01B) resolves this — lower-numbered sprites appear in front. Verify the ordering (shirt over club over trousers, or similar) matches the intended visual layering throughout all 40 frames.

---

## Related Documents

- `docs/c64_golf_rendering_architecture.md` — Layered rendering, sprite budget state machine
- `docs/c64_ultimate_reference.md` — REU registers, sprite hardware reference
- `docs/c64_demo_techniques_reference.md` — Sprite multiplexer, raster techniques
