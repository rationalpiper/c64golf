# C64 Ultimate Audio-Visual Complexity Matrix

## Purpose

This document maps **audio complexity** against **graphics/interaction complexity** to help determine what combinations are achievable within CPU budget constraints. Use this as a quick reference when designing game sections.

---

## The Fundamental Budget

### PAL Frame Budget: ~19,656 cycles

```
┌─────────────────────────────────────────────────────────────┐
│                    CYCLE BUDGET PER FRAME                   │
├─────────────────────────────────────────────────────────────┤
│  Total available:              ~19,656 cycles               │
│  Minus VIC-II bad lines:       ~1,000 cycles                │
│  ─────────────────────────────────────────────              │
│  Practical budget:             ~18,500 cycles (100%)        │
│                                                             │
│  Divided among:                                             │
│    • Graphics effects          (variable)                   │
│    • Gameplay logic            (variable)                   │
│    • Audio player routines     (variable)                   │
│    • System overhead           (~2-3%)                      │
└─────────────────────────────────────────────────────────────┘
```

### Key Insight: Ultimate Audio Module

Traditional sample playback consumed 20-80% CPU. The **Ultimate Audio Module eliminates this entirely** by playing samples directly from REU via DMA. This changes everything—samples are now "free."

However, **SID music players still require CPU time** regardless of whether you're using real SIDs or emulated UltiSIDs.

---

## Audio Complexity Levels

### Level A: Maximum Audio (20-25% CPU)

**Configuration:**
- 6-8 SIDs active (18-24 voices)
- Complex multi-SID player routine
- Multiple simultaneous sample streams via Ultimate Audio Module
- Dynamic mixing and effects

**CPU Cost Breakdown:**
```
Multi-SID player (8 SIDs):     ~15-20%
Sample triggers/management:     ~2-3%
Sound effect queue:             ~2-3%
────────────────────────────────────────
Total:                          ~20-25%
```

**Best Used For:**
- Title screens
- Credits sequences
- Loading screens
- Full cutscenes (no interaction)
- Audio demos/showcases

**Audio Characteristics:**
- Full orchestral arrangements
- Layered harmonies across multiple SIDs
- Simultaneous voice samples + SID music
- Rich stereo separation
- Complex filter sweeps and modulation

---

### Level B: High Audio (12-18% CPU)

**Configuration:**
- 4-6 SIDs active (12-18 voices)
- Moderate complexity player routine
- Sampled sound effects via Ultimate Audio Module
- Background ambience samples

**CPU Cost Breakdown:**
```
Multi-SID player (4-6 SIDs):   ~10-14%
Sample triggers:                ~1-2%
Sound effect management:        ~1-2%
────────────────────────────────────────
Total:                          ~12-18%
```

**Best Used For:**
- Hybrid sections (corridor walks, dramatic moments)
- Story sequences with light interaction
- Boss introductions
- Menu screens with animation
- Dialogue scenes

**Audio Characteristics:**
- Rich multi-voice melodies
- Dedicated SID for bass/drums separation
- Voice clips and ambient samples
- Dynamic music (can react to simple events)

---

### Level C: Moderate Audio (8-12% CPU)

**Configuration:**
- 2-3 SIDs active (6-9 voices)
- Standard stereo player routine
- Triggered sound effects via Ultimate Audio Module
- Occasional voice samples

**CPU Cost Breakdown:**
```
Stereo SID player (2-3 SIDs):  ~6-9%
Sound effect triggers:          ~1-2%
Effect prioritization:          ~1%
────────────────────────────────────────
Total:                          ~8-12%
```

**Best Used For:**
- Standard gameplay
- Exploration sections
- Puzzle areas
- Shops/inventory screens
- Dialogue with gameplay

**Audio Characteristics:**
- Full melodic music with accompaniment
- Stereo positioning
- Responsive sound effects (jumps, pickups, hits)
- Room for musical variation

---

### Level D: Efficient Audio (5-8% CPU)

**Configuration:**
- 1-2 SIDs active (3-6 voices)
- Lightweight player routine
- Essential sound effects only
- Minimal samples

**CPU Cost Breakdown:**
```
Basic SID player (1-2 SIDs):   ~4-6%
Essential SFX:                  ~1-2%
────────────────────────────────────────
Total:                          ~5-8%
```

**Best Used For:**
- Intense action sequences
- Boss battles
- Time-critical gameplay
- Sections with heavy graphics effects
- Performance-critical moments

**Audio Characteristics:**
- Focused, driving music
- Prioritized sound effects
- May sacrifice musical complexity for gameplay feedback
- "Action theme" style—rhythm-focused

---

### Level E: Minimal Audio (2-4% CPU)

**Configuration:**
- 1 SID active (3 voices)
- Minimal player or drone-based
- Only critical sound effects
- No samples during peak load

**CPU Cost Breakdown:**
```
Minimal SID player:            ~2-3%
Critical SFX only:             ~0-1%
────────────────────────────────────────
Total:                          ~2-4%
```

**Best Used For:**
- Maximum graphics mode (FLI, side borders)
- Demo-style effect showcases
- Technical achievement sections
- "All-in on visuals" moments

**Audio Characteristics:**
- Ambient drone or simple loop
- Minimal melodic content
- Sound effects may be SID-based (no player call needed)
- Or: complete silence for dramatic effect

---

### Level F: Silent/Ambient (0-1% CPU)

**Configuration:**
- SID in static drone mode (no player updates)
- Or complete silence
- Ultimate Audio Module ambient loop (0% CPU)

**Use Cases:**
- Absolute maximum graphics requirement
- Tension through silence
- Ambient wind/environment via Ultimate Audio only

---

## Graphics/Interaction Complexity Levels

### Level 1: Full Demo Effects (80-95% CPU for graphics)

**Characteristics:**
- FLI/NUFLI display
- Side border opening (cycle-exact every line)
- Full-screen tech-tech
- Complex sprite crunching

**Interaction:** None (or single button to skip)

**Remaining for audio:** 5-20%

---

### Level 2: Heavy Demo Effects (60-80% CPU)

**Characteristics:**
- Full-screen plasma
- DYCP with animation
- Top/bottom border sprites
- Heavy sprite multiplexing (30+ sprites)
- Multiple simultaneous raster effects

**Interaction:** None or minimal (button press)

**Remaining for audio:** 20-40%

---

### Level 3: Moderate Demo Effects (40-60% CPU)

**Characteristics:**
- Partial-screen plasma or DYCP
- Split-screen zones (effect + simple graphics)
- Raster bars + color cycling
- Sprite multiplexing (15-25 sprites)
- Parallax scrolling

**Interaction:** Simple movement (hybrid corridor)

**Remaining for audio:** 40-60%

---

### Level 4: Enhanced Gameplay Graphics (25-40% CPU)

**Characteristics:**
- Hardware scrolling with parallax
- Animated background elements
- Sprite multiplexing (8-15 sprites)
- Raster color effects (sky gradients, water)
- Character animation

**Interaction:** Movement + simple actions

**Remaining for audio:** 60-75%

---

### Level 5: Standard Gameplay Graphics (15-25% CPU)

**Characteristics:**
- Hardware scrolling
- 8 hardware sprites
- Animated characters
- Simple raster splits
- Color RAM animation

**Interaction:** Full gameplay (movement, combat, interactions)

**Remaining for audio:** 75-85%

---

### Level 6: Minimal Graphics (5-15% CPU)

**Characteristics:**
- Static or simple scrolling background
- Few sprites
- Minimal animation
- Text-heavy screens
- Menu/inventory displays

**Interaction:** Full interaction, complex game logic, AI

**Remaining for audio:** 85-95%

---

## The Compatibility Matrix

```
                    GRAPHICS/INTERACTION COMPLEXITY
                    ───────────────────────────────────────────────────
                    Level 1   Level 2   Level 3   Level 4   Level 5   Level 6
                    Full Demo Heavy Fx  Moderate  Enhanced  Standard  Minimal
                    (80-95%)  (60-80%)  (40-60%)  (25-40%)  (15-25%)  (5-15%)
┌─────────────────┬─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
│ AUDIO           │         │         │         │         │         │         │
│ COMPLEXITY      │         │         │         │         │         │         │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level A         │         │         │         │         │         │         │
│ Maximum (20-25%)│   ❌    │   ❌    │   ⚠️    │   ✅    │   ✅    │   ✅    │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level B         │         │         │         │         │         │         │
│ High (12-18%)   │   ❌    │   ⚠️    │   ✅    │   ✅    │   ✅    │   ✅    │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level C         │         │         │         │         │         │         │
│ Moderate (8-12%)│   ⚠️    │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level D         │         │         │         │         │         │         │
│ Efficient (5-8%)│   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level E         │         │         │         │         │         │         │
│ Minimal (2-4%)  │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │
├─────────────────┼─────────┼─────────┼─────────┼─────────┼─────────┼─────────┤
│ Level F         │         │         │         │         │         │         │
│ Silent (0-1%)   │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │   ✅    │
└─────────────────┴─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘

Legend:
  ✅ = Comfortable fit, room to spare
  ⚠️ = Possible but tight, requires careful optimization
  ❌ = Not feasible, over budget
```

---

## Practical Scenario Guide

### Scenario 1: Title Screen
**Goal:** Maximum impact, establish game's audio-visual identity

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 2-3 (plasma background, logo animation, raster effects) |
| Interaction | Level 0-1 (press fire to start) |
| Audio | **Level A: Maximum** |
| Configuration | 6-8 SIDs, orchestral theme, voice sample: "DUSTY GULCH" |

**Budget:**
```
Graphics (plasma + logo):     ~50-60%
Interaction:                  ~0%
Audio (full orchestra):       ~20-25%
Headroom:                     ~15-30%  ✅
```

---

### Scenario 2: Loading Screen
**Goal:** Keep player engaged during disk/REU operations

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 6 (loading bar, maybe simple animation) |
| Interaction | None |
| Audio | **Level A: Maximum** |
| Configuration | Full 8-SID showcase, samples, "loading music" tradition |

**Budget:**
```
Graphics (loading bar):       ~5-10%
Loading operations:           ~10-20% (varies)
Audio (maximum):              ~20-25%
Headroom:                     ~45-65%  ✅
```

**Note:** Loading screens are audio showcases! Use them.

---

### Scenario 3: Cutscene (Full)
**Goal:** Cinematic storytelling, no gameplay

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 1-2 (FLI images, DYCP text, animations) |
| Interaction | Level 1 (skip button) |
| Audio | **Level B-C: High to Moderate** |
| Configuration | 4-6 SIDs, dramatic scoring, voice samples for dialogue |

**Budget:**
```
Graphics (FLI + effects):     ~70-85%
Interaction:                  ~1%
Audio (high):                 ~12-18%
Headroom:                     ~0-15%  ⚠️ (tight but works)
```

**Tip:** FLI display is expensive. If you need maximum audio during FLI, pre-render with simpler music and add samples via Ultimate Audio.

---

### Scenario 4: Hybrid Section (Cowboy Enters Town)
**Goal:** Spectacular visuals with simple player interaction

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 3 (split-screen: sunset rasters + town) |
| Interaction | Level 2-3 (walk left/right) |
| Audio | **Level B: High** |
| Configuration | 4 SIDs: tension theme. Ultimate Audio: footsteps, harmonica, ambient wind |

**Budget:**
```
Graphics (split-screen):      ~40-50%
Gameplay (walking):           ~5%
Audio (high):                 ~15%
Headroom:                     ~30-40%  ✅
```

**This is the sweet spot for hybrid sections.**

---

### Scenario 5: Exploration Gameplay
**Goal:** Player explores town, talks to NPCs, investigates

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 4-5 (scrolling town, NPC sprites, animations) |
| Interaction | Full (walk, interact, inventory) |
| Audio | **Level C: Moderate** |
| Configuration | 2-3 SIDs: ambient western theme. Ultimate Audio: footsteps, door sounds, voice clips |

**Budget:**
```
Graphics (scrolling + NPCs):  ~25-35%
Gameplay (full interaction):  ~20-30%
Audio (moderate):             ~10%
Headroom:                     ~25-45%  ✅
```

---

### Scenario 6: Combat/Action Sequence
**Goal:** Intense gameplay, responsive feedback

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 4 (fast scrolling, multiple enemies, projectiles) |
| Interaction | Full + intense (shooting, dodging, timing-critical) |
| Audio | **Level C-D: Moderate to Efficient** |
| Configuration | 2 SIDs: driving action music. Ultimate Audio: gunshots, impacts, grunts |

**Budget:**
```
Graphics (action scene):      ~30-40%
Gameplay (combat logic):      ~25-35%
Audio (moderate):             ~10%
Headroom:                     ~15-35%  ✅
```

**Priority:** Gameplay feedback sounds (gunshots, hits) MUST be responsive. Music can be simpler.

---

### Scenario 7: Boss Battle
**Goal:** Maximum gameplay intensity + dramatic presentation

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 3-4 (large boss sprite, effects, health bars) |
| Interaction | Full combat |
| Audio | **Level C: Moderate** |
| Configuration | 2-3 SIDs: boss theme (intense, recognizable). Ultimate Audio: boss roars, player damage, weapon impacts |

**Budget:**
```
Graphics (boss + arena):      ~35-45%
Gameplay (boss AI + combat):  ~25-35%
Audio (moderate):             ~10%
Headroom:                     ~10-30%  ⚠️ (tighter, but achievable)
```

**Tip:** Boss music should be memorable! Consider dedicating 3 SIDs and accepting tighter graphics budget.

---

### Scenario 8: Dialogue/Story Moment (In-Game)
**Goal:** Story delivery without stopping gameplay feel

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 5-6 (character portraits, text box, simple background) |
| Interaction | Button to advance, maybe choices |
| Audio | **Level B: High** |
| Configuration | 3-4 SIDs: emotional underscore. Ultimate Audio: character voice samples |

**Budget:**
```
Graphics (portraits + text):  ~15-20%
Interaction:                  ~5%
Audio (high):                 ~15%
Headroom:                     ~60%  ✅ (very comfortable)
```

**This is why dialogue scenes can have great music!**

---

### Scenario 9: Final Boss + Ending Sequence
**Goal:** Everything you've got—ultimate spectacle

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Variable (start Level 4, transition to Level 2 for ending) |
| Interaction | Full combat → None (ending cutscene) |
| Audio | **Level B → A** (escalate as gameplay ends) |
| Configuration | Start 3 SIDs, crescendo to 6-8 SIDs as boss falls. Ultimate Audio: voice acting, orchestral hits |

**Strategy:**
```
Phase 1 (Combat):
  Graphics: 40%, Gameplay: 30%, Audio: 12%  (3 SIDs)
  
Phase 2 (Boss Defeated - Hybrid):
  Graphics: 50%, Gameplay: 5%, Audio: 18%   (5 SIDs)
  
Phase 3 (Victory Cutscene):
  Graphics: 60%, Gameplay: 0%, Audio: 25%   (8 SIDs)
```

**Dynamic audio scaling creates emotional arc!**

---

### Scenario 10: Menu/Inventory Screen
**Goal:** Functional UI with atmosphere

| Aspect | Recommendation |
|--------|----------------|
| Graphics | Level 6 (static layout, item sprites, text) |
| Interaction | Full menu navigation |
| Audio | **Level B-C: High to Moderate** |
| Configuration | 3-4 SIDs: menu theme or ambient continuation. Ultimate Audio: UI sounds (select, equip, error) |

**Budget:**
```
Graphics (menu UI):           ~10%
Menu logic:                   ~10-15%
Audio (high):                 ~15%
Headroom:                     ~60%  ✅
```

**Menus are a great place for memorable music!** Players spend time here.

---

## Audio Scaling Strategies

### Strategy 1: Dynamic SID Count

Change active SID count based on current scene demands:

```asm
; Scene transition: reduce SIDs for heavy graphics
reduce_audio_for_effects:
    lda #3
    sta active_sid_count
    jsr reconfigure_player
    rts

; Scene transition: increase SIDs for light graphics  
maximize_audio:
    lda #8
    sta active_sid_count
    jsr reconfigure_player
    rts
```

### Strategy 2: Player Routine Variants

Maintain multiple player routines of different complexity:

| Routine | SIDs | Features | CPU Cost |
|---------|------|----------|----------|
| `player_full` | 8 | All features, filters, arpeggios | ~20% |
| `player_standard` | 4 | Full features | ~12% |
| `player_light` | 2 | Basic playback | ~7% |
| `player_minimal` | 1 | Essential only | ~4% |

### Strategy 3: Ultimate Audio Offloading

When CPU is tight, shift complexity to Ultimate Audio Module:

**Standard approach:**
```
SID: Melody + Bass + Drums + Arpeggios = 12% CPU
```

**Offloaded approach:**
```
SID: Melody + Bass = 6% CPU
Ultimate Audio: Drum loop sample = 0% CPU
Ultimate Audio: Arpeggio sample = 0% CPU
Total: 6% CPU (half the cost!)
```

### Strategy 4: Pre-Rendered Audio Segments

For ultra-tight CPU moments:
1. Pre-record SID music as sample
2. Play via Ultimate Audio Module (0% CPU)
3. Lose interactivity but gain cycles

**Use for:** FLI sequences, maximum effect moments, brief intense sections

---

## Quick Reference Card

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

## Sample Configurations by Game Moment

### Western Game Example

| Moment | Graphics | Audio | SIDs | Ultimate Audio |
|--------|----------|-------|------|----------------|
| Title screen | Plasma + logo | Full orchestra | 6 | Voice: "DUSTY GULCH" |
| Loading | Progress bar | Showcase theme | 8 | Ambient wind |
| Town arrival (hybrid) | Sunset rasters | Tension theme | 4 | Footsteps, harmonica |
| Town exploration | Scrolling streets | Ambient western | 3 | Footsteps, doors |
| Saloon interior | Parallax bar scene | Piano tune | 2 | Chatter sample loop |
| Dialogue | Portraits | Emotional underscore | 4 | Voice clips |
| Shootout | Fast action | Driving action | 2 | Gunshots, impacts |
| Sheriff boss | Large sprite boss | Intense boss theme | 3 | Taunts, bullet richochets |
| Victory | FLI artwork | Triumphant fanfare | 6 | "Justice prevails!" |
| Credits | Plasma + scroll | Full credits theme | 8 | Cast voice samples |

---

## Optimization Tips

### For Maximum Audio Quality
1. Use loading screens as audio showcases
2. Dialogue scenes have CPU headroom—use it!
3. Title screens set expectations—invest in audio
4. Credits can go all-out on audio

### For Maximum Graphics Quality
1. Accept minimal SID (or silence) for FLI
2. Use Ultimate Audio drone/loop (0% CPU) instead of SID player
3. Pre-render audio as samples for brief intense moments
4. Side borders demand nearly everything—plan accordingly

### For Best Balance
1. Hybrid sections (Level 3 graphics + Level B audio) are the sweet spot
2. Standard gameplay (Level 5 graphics + Level C audio) leaves good headroom
3. Save maximum audio for low-graphics moments (story, menus)
4. Save maximum graphics for lower-audio moments (action climax)

---

## Document Summary

The C64 Ultimate's **Ultimate Audio Module** removes the traditional sample playback CPU cost, but **SID player routines still require 5-25% CPU** depending on complexity.

**Key Takeaways:**
1. Plan audio and graphics budgets together, not separately
2. Use the compatibility matrix to verify combinations
3. Scale SID count dynamically based on scene demands
4. Offload to Ultimate Audio Module when CPU is tight
5. Reserve maximum audio for low-interaction moments
6. Accept audio simplicity during graphics showcases

**The goal:** Every moment has appropriate audio-visual balance, never exceeding budget, always maximizing impact within constraints.

---

*Document created for C64 Ultimate game development project*
*Complements: c64_hybrid_sections_reference.md, c64_ultimate_audio_reference.md*
*Last updated: December 2024*
