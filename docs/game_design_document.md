# C64 Golf — Game Design Document

*Status: STUB — decisions to be made before first code sprint*  
*Created: April 2026*

---

## 1. High-Level Concept

A Leaderboard-inspired golf game for the C64 Ultimate. Familiar enough to trigger nostalgia for classic C64 golf, but visually and mechanically richer than anything possible on original hardware. Plays like a love letter to Leaderboard, looks like nothing the C64 ever produced.

**Target audience:** C64 enthusiasts and retro gamers who remember Leaderboard.  
**Platform:** C64 Ultimate (C64U) exclusively — not targeting stock C64.  
**Tone:** Authentic retro feel with demo-quality presentation.

---

## 2. Core Gameplay Loop

```
Select club → Aim direction → Execute swing → Ball in flight → 
View result → [Repeat until holed] → Scorecard → Next hole
```

---

## 3. Swing Mechanic

> **DECISION REQUIRED:** Choose one of the following models.

### Option A: Three-Click (Leaderboard-style)
1. **Click 1** — starts the power bar moving
2. **Click 2** — sets power (stop the bar)
3. **Click 3** — sets accuracy (stop a second oscillating indicator)

*Familiar to any Leaderboard player. Low skill floor, moderate ceiling.*

### Option B: Two-Click
1. **Click 1** — starts the power bar
2. **Click 2** — sets power AND accuracy simultaneously (based on timing)

*Simpler, faster. Used by many modern golf games.*

### Option C: Analog Hold
- **Hold** fire to charge power, **release** to swing
- Accuracy determined by a separate aim-wobble indicator

*More intuitive on joystick. No precedent on C64.*

**CURRENT DECISION:** ________________

---

## 4. Club Selection

> **DECISION REQUIRED**

### Option A: Manual (Leaderboard-style)
Player selects from full bag: Driver, 3W, 5W, 2–9 Iron, PW, SW, Putter  
*Authentic simulation feel. Requires UI screen between shots.*

### Option B: Simplified Set
Driver, Long Iron, Short Iron, Wedge, Putter — 5 clubs only  
*Faster play, less decision fatigue. More arcade-y.*

### Option C: Auto-Suggest
Game suggests the "correct" club; player can override  
*Helps newer players, keeps game moving.*

**CURRENT DECISION:** ________________

---

## 5. Wind System

> **DECISION REQUIRED**

- **Wind indicator:** Compass rose with speed (mph/kph) shown on HUD
- **Visual representation:** Flag animation (sprite)
- **Strength range:** 0–30mph? 0–20mph?
- **Direction model:** Fixed per hole? Changes each shot? Changes mid-flight?
- **Effect on ball:** Proportional to club distance (Driver affected more than putter)

**CURRENT DECISION:** ________________

---

## 6. Scoring System

> **DECISION REQUIRED**

### Standard golf scoring
- Par 3 / Par 4 / Par 5 holes
- Birdie (-1), Eagle (-2), Par (0), Bogey (+1), Double Bogey (+2)
- Stroke play: lowest total score wins

### Display
- Per-hole scorecard after each hole
- Running total shown during round
- Final leaderboard at end of round

**STROKE LIMIT PER HOLE:** _______ (Leaderboard used 8 — after that, pick up and move on)

---

## 7. Course Design

### Number of Courses to Ship
> **DECISION REQUIRED:** 1 course (18 holes)? 2 courses? More?  
> Suggested for v1.0: **2 courses, 18 holes each**

### Biomes / Visual Themes
- [ ] Parkland (green fairways, trees, traditional)
- [ ] Links (coastal, rough, windy)
- [ ] Desert / Coastal / Mountain — *to be decided*

Each biome has its own sky panorama set and course visual style.

### Course Generation
Courses generated procedurally from a seed + biome tag (see `assets/courses/course_01.json`).  
This allows easy creation of additional courses without hand-crafting each hole.

### Hole Layout Elements
- Tee box (starting position)
- Fairway (safe landing area)
- Rough (penalty: reduced control)
- Sand bunkers
- Water hazards (stroke penalty)
- Green + flag (pin position varies)
- OB markers (out of bounds = stroke + distance penalty)

---

## 8. Multiplayer

> **DECISION REQUIRED**

### Option A: Hot-seat 2–4 players
Players share one joystick, taking turns. Simple, no extra hardware.

### Option B: Single player only for v1.0
Focus on solo experience with a quality AI opponent or ghost mode.

### Option C: Two-joystick simultaneous display
Both players' positions shown on same screen — complex UI.

**CURRENT DECISION:** ________________

---

## 9. HUD / Interface

Elements to show during a hole:
- [ ] Hole number and par
- [ ] Distance to pin (yards/meters)
- [ ] Current club and estimated distance
- [ ] Wind speed and direction
- [ ] Shot count / score so far
- [ ] Power/accuracy bar (during swing)

**Layout:** To be designed. Preference: minimal HUD using character mode below the 3D view.

---

## 10. What Makes This Feel Different from Leaderboard

| Leaderboard (1986) | This Game |
|--------------------|-----------|
| 7 polygons per hole | 20–30+ polygons, richer terrain |
| 3–4 sec render time | Near-instant at 48MHz |
| Flat monochrome sky | AFLI sky panoramas with gradients |
| 4 courses, identical biome | Multiple distinct biomes |
| Mono SID music | 4–6 SID chips, atmospheric soundtrack |
| No trees/detail sprites | Bitmap-stamped trees and vegetation, with sprites reserved for gameplay |
| 160×200 multicolor | AFLI 320×200 with dithered color |

---

## 11. Open Design Questions

1. Swing mechanic (see §3)
2. Club count (see §4)
3. Wind behavior model (see §5)
4. Stroke limit per hole
5. Number of courses to ship at launch
6. Biome selection (which 2–3?)
7. Multiplayer model (see §8)
8. Difficulty levels? (Beginner / Pro wind effects?)
9. Sound effects: PCM samples vs SID synthesis?
10. Golfer animation: how many swing frames? Male/female option?
11. Camera model: fixed behind ball (Leaderboard) vs. rotatable?
12. Save/resume support? (REU-backed save state?)

---

## 12. Out of Scope (v1.0)

- Online multiplayer
- Course editor for end users
- Real-world licensed courses
- Commentary / speech samples
- Statistics tracking between sessions

---

*This document should be updated as design decisions are finalized. Keep the "CURRENT DECISION" fields filled in so Claude CLI knows what's settled vs. open.*
