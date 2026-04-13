# C64 Ultimate Audio Development Reference

## Purpose
This document serves as a technical reference for Claude when assisting with audio development for C64 Ultimate games. It contains tool specifications, workflow details, code examples, and troubleshooting information.

---

## Hardware Specifications

### Multi-SID Configuration (Ultimate 64)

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

### SID Register Map (Per SID, offset from base address)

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

### Ultimate Audio Module

- 7 simultaneous PCM voices
- Direct REU playback (no CPU overhead)
- 8-bit samples
- Stereo output
- Synchronized with SID

### Traditional Sample Playback Comparison

| Method | Bits | CPU Usage | Notes |
|--------|------|-----------|-------|
| $D418 Volume | 4-bit | ~20% @ 8KHz | Works well on 6581 |
| Pulse Width Mod | 8-bit | ~30% | Better on 8580 |
| Combined Waveform | 8-bit | ~25% | Cross-SID compatible |
| Ultimate Audio | 8-bit | 0% | Hardware accelerated |

---

## Tool Installation Commands

### Demucs (Stem Separation)
```bash
pip install demucs

# Basic usage - separate into 4 stems
demucs track.mp3

# Two-stem mode (vocals + instruments)
demucs --two-stems=vocals track.mp3

# Output location
# ./separated/htdemucs/track/{bass,drums,other,vocals}.wav
```

### Basic Pitch (Audio to MIDI)
```bash
pip install basic-pitch

# Convert audio to MIDI
basic-pitch output_folder/ input.wav

# Multiple files
basic-pitch output_folder/ bass.wav melody.wav

# Output: output_folder/input_basic_pitch.mid
```

### ChiptuneSAK (MIDI to SID)
```bash
git clone https://github.com/c64cryptoboy/ChiptuneSAK.git
cd ChiptuneSAK
python -m venv venv
source venv/bin/activate  # Linux/Mac
# .\venv\Scripts\activate  # Windows

pip install -r requirements.txt
pip install --editable .

# Verify installation
python -m unittest discover -p "*Test.py"
```

### GoatTracker 2
```bash
# Download from SourceForge
# https://sourceforge.net/projects/goattracker2/

# Linux compilation
sudo apt install libsdl1.2-dev
make

# Run
./goattrk2
./gt2stereo  # For 2-SID version
```

### SID-Wizard
```bash
# Download from hermit.sidrip.com or SourceForge
# https://sourceforge.net/projects/sid-wizard/

# Includes SWMconvert for MIDI conversion
SWMconvert music.mid
```

---

## ChiptuneSAK Code Examples

### Basic MIDI to GoatTracker Conversion

```python
import chiptunesak
from chiptunesak import MIDI, GoatTracker

# Load MIDI file
chirp_song = MIDI().to_chirp('input.mid')

# View track information
print(f"Tracks: {len(chirp_song.tracks)}")
for i, track in enumerate(chirp_song.tracks):
    print(f"  {i}: {track.name}")

# Quantize to clean up timing (32nd notes)
chirp_song.quantize(32)

# Export to GoatTracker
GoatTracker().to_file(chirp_song, 'output.sng')
```

### Merging Multiple MIDI Files

```python
import chiptunesak
from chiptunesak import MIDI, GoatTracker

# Load separate stem MIDI files
bass = MIDI().to_chirp('bass.mid')
melody = MIDI().to_chirp('melody.mid')
harmony = MIDI().to_chirp('harmony.mid')

# Rename tracks for clarity
bass.tracks[0].name = "Bass"
melody.tracks[0].name = "Lead"
harmony.tracks[0].name = "Harmony"

# Merge into single song
from chiptunesak.base import merge_songs
combined = merge_songs([bass, melody, harmony])

# Quantize
combined.quantize(16)  # 16th notes

# Export
GoatTracker().to_file(combined, 'combined.sng')
```

### Chord Splitting for Limited Polyphony

```python
import chiptunesak
from chiptunesak import MIDI, GoatTracker

chirp_song = MIDI().to_chirp('input.mid')

# Split chords into separate voices (max 3 for single SID)
# This is handled by ChiptuneSAK's polyphony transformation
for track in chirp_song.tracks:
    # Split any chords into arpeggio patterns
    track.split_polyphony(max_voices=3, method='arpeggio')

GoatTracker().to_file(chirp_song, 'output.sng')
```

### Processing with Metadata

```python
import chiptunesak
from chiptunesak import MIDI, GoatTracker

chirp_song = MIDI().to_chirp('input.mid')

# Set metadata
chirp_song.metadata.name = "Game Theme"
chirp_song.metadata.composer = "Your Name"
chirp_song.metadata.ppq = 960  # Pulses per quarter note

# Scale tempo if needed
chirp_song.metadata.qpm = 120  # Quarter notes per minute

# Quantize to 32nd notes
chirp_song.quantize(32)

# Move tracks in time if needed
chirp_song.move_ticks(-960)  # Shift earlier by one quarter note

GoatTracker().to_file(chirp_song, 'output.sng')
```

---

## GoatTracker Quick Reference

### Keyboard Shortcuts
```
F1        - Play song from beginning
F2        - Play from current position
F3        - Play one pattern
F4        - Stop playback
F5        - Go to pattern mode
F6        - Go to song mode
F7        - Go to instrument mode
F9        - Pack and save PRG/SID
F10       - Load song/instrument
F11       - Save song/instrument
F12       - Help screen
Space     - Toggle jam mode
```

### Pattern Commands
```
0XY - Do nothing
1XY - Portamento up (speed XY)
2XY - Portamento down
3XY - Toneportamento
4XY - Vibrato (X=speed, Y=depth)
5XY - Set Attack/Decay
6XY - Set Sustain/Release
7XY - Set waveform
8XY - Set wavetable pointer
9XY - Set pulsetable pointer
AXY - Set filtertable pointer
BXY - Set filter control
CXY - Set filter cutoff (hi nibble)
DXY - Set mastervolume
EXY - Funktempo (XY=speed on even/odd rows)
FXY - Set tempo
```

### Waveform Values
```
$10 - Triangle
$20 - Sawtooth
$40 - Pulse
$80 - Noise
$11 - Triangle + Gate
$21 - Sawtooth + Gate
$41 - Pulse + Gate
$81 - Noise + Gate
```

---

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

### Filter Sweep Sound
```
Wavetable:
01: 41 00   ; Pulse + Gate
02: 40 00   ; Sustain

Filtertable:
01: 90 00   ; Set filter cutoff low
02: 01 10   ; Sweep up slowly
03: 01 10   ; Continue sweep
04: FF      ; Loop or end

Filter control: $F1 (resonance F, voice 1)
```

---

## Multi-SID Player Architecture

### Memory Layout for 8-SID Music

```
REU Bank Allocation:
Banks 60-79:  Music data (1.25MB)
  60-63:      SID 1-2 patterns and instruments
  64-67:      SID 3-4 patterns and instruments
  68-71:      SID 5-6 patterns and instruments
  72-75:      SID 7-8 patterns and instruments
  76-79:      Shared sequences, tempo data
```

### Player Routine Skeleton (Assembly)

```asm
; Multi-SID player framework
; Call at 50Hz (PAL) or 60Hz (NTSC)

PLAYER_INIT:
    ; Initialize all 8 SIDs
    LDX #$00
.init_loop:
    LDA #$00
    STA $D400,X     ; SID 1
    STA $D420,X     ; SID 2
    STA $D440,X     ; SID 3
    STA $D460,X     ; SID 4
    STA $D480,X     ; SID 5
    STA $D4A0,X     ; SID 6
    STA $D4C0,X     ; SID 7
    STA $D4E0,X     ; SID 8
    INX
    CPX #$19
    BNE .init_loop
    RTS

PLAYER_PLAY:
    ; Called every frame
    JSR update_sid_1_2
    JSR update_sid_3_4
    JSR update_sid_5_6
    JSR update_sid_7_8
    JSR advance_sequence
    RTS
```

### Combining Multiple GoatTracker Songs

Strategy for 8-SID playback:
1. Create 4 separate 2-SID songs in GoatTracker Stereo
2. Export each as relocatable code
3. Write wrapper that calls all 4 play routines
4. Synchronize with shared tempo counter

```asm
; Wrapper for 4 x 2-SID songs
MUSIC_PLAY:
    JSR SONG_A_PLAY     ; SID 1-2 at $D400/$D420
    JSR SONG_B_PLAY     ; SID 3-4 at $D440/$D460
    JSR SONG_C_PLAY     ; SID 5-6 at $D480/$D4A0
    JSR SONG_D_PLAY     ; SID 7-8 at $D4C0/$D4E0
    RTS
```

---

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

### Power-Up
```
AD: $58, SR: $88
Wavetable:
01: 41 10   ; Start low
02: 40 01   ; Pitch up
03: FE 02   ; Loop pitch up
04: 00      ; End after timeout

Pulsetable:
01: 80 00   ; Narrow pulse
02: 01 04   ; Widen
03: FE 02   ; Loop
```

---

## Troubleshooting

### Common MIDI Conversion Issues

| Problem | Cause | Solution |
|---------|-------|----------|
| Notes missing | Polyphony too high | Split tracks, use chord splitting |
| Timing off | Wrong PPQ | Adjust quantization, check tempo |
| Wrong octave | Octave offset | Transpose in ChiptuneSAK |
| Too fast/slow | Tempo mismatch | Scale tempo metadata |

### GoatTracker Issues

| Problem | Cause | Solution |
|---------|-------|----------|
| No sound | Volume 0 | Check $D418 / mastervolume |
| Clicks/pops | No gate-off | Add release time to instruments |
| Muddy sound | Filter wrong | Check filter enable bits |
| Out of tune | PAL/NTSC | Use correct frequency table |

### Multi-SID Issues

| Problem | Cause | Solution |
|---------|-------|----------|
| Only 1 SID works | Address wrong | Verify SID base addresses |
| Desync between SIDs | Timing | Use single tempo source |
| Interference | Shared filter | Each SID has own filter |

---

## REU Audio Storage

### Recommended Memory Map

```
Banks 128-191 (4MB): Audio samples
  128-143:  Music samples (1MB)
  144-159:  Voice samples (1MB)
  160-175:  Sound effects (1MB)
  176-191:  Spare/expansion (1MB)

Banks 60-79 (1.25MB): SID music data
  60-67:    Current level music
  68-75:    Cutscene music
  76-79:    Shared instruments/patterns
```

### Sample Rate Guidelines

| Sample Rate | Quality | REU Space/Second |
|-------------|---------|------------------|
| 8 KHz | Phone | 8 KB |
| 11 KHz | AM Radio | 11 KB |
| 22 KHz | FM Radio | 22 KB |
| 44 KHz | CD | 44 KB |

For 4MB sample storage at 11KHz: ~6 minutes of audio

---

## External Resources

### Documentation
- GoatTracker Manual: Built into program (F12)
- ChiptuneSAK Docs: https://chiptunesak.readthedocs.io/
- SID-Wizard: http://hermit.sidrip.com
- High Voltage SID Collection: https://hvsc.c64.org/

### Sample Libraries
- HVSC (High Voltage SID Collection): 50,000+ SID files for reference
- CSDb (Commodore Scene Database): Demo music and tools

### Communities
- Lemon64 Forums: https://www.lemon64.com/forum/
- ChipMusic.org: https://chipmusic.org/
- CSDb: https://csdb.dk/

---

## Version History

- 2024-12: Initial reference document created
- Covers: Demucs, Basic Pitch, ChiptuneSAK, GoatTracker, SID-Wizard
- Target: C64 Ultimate with 8-SID configuration
