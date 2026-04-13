# C64 Asset Sources Reference

A curated list of sources for "off the shelf" graphics, code, and other assets useful for C64 Ultimate game development.

*Document created: December 2025*
*Last updated: December 2025*

---

## Table of Contents

1. [Sprites](#sprites)
2. [Character Sets / Fonts](#character-sets--fonts)
3. [Background Graphics / Artwork](#background-graphics--artwork)
4. [Tilesets](#tilesets)
5. [Sound Effects](#sound-effects)
6. [Music / SID Files](#music--sid-files)
7. [Code Libraries](#code-libraries)
8. [Tools](#tools) *(placeholder)*

---

## Sprites

### Primary Sources

#### The Spriters Resource - Commodore 64 Section
- **URL:** https://www.spriters-resource.com/commodore_64/
- **Content:** 320+ sprite assets ripped from 121 C64 games
- **Format:** PNG sprite sheets
- **Notable Collections:**
  - The Great Giana Sisters (42 assets) - platformer characters, enemies, items
  - Impossible Mission - character animations
  - International Karate - fighting game characters
  - Teenage Mutant Ninja Turtles - action game sprites
- **License:** Ripped from commercial games - use for reference/learning; modify substantially for original work
- **Notes:** Well-organized, searchable by game. Good for studying animation frame counts and classic design patterns.

#### Code-Cop C64 Sprite Gallery
- **URL:** https://home-2002.code-cop.org/c64/
- **Content:** 50+ original animated sprites from various games
- **Format:** Original C64 binary format (no conversion needed), also available as ZIP download (68 KB)
- **Notable Features:**
  - Sprites are in exact C64 format - no conversion required
  - Java applet displays animations (may require older browser/plugin)
  - Download all sprites in one ZIP file
- **License:** Mixed - some may be copyrighted from original games
- **Notes:** The binary format makes these immediately usable in your development environment.

#### Code-Cop C64 Character Set Gallery
- **URL:** https://home-2002.code-cop.org/c64/
- **Content:** 615 user-defined character sets
- **Format:** Original C64 charset format
- **Notes:** While technically "character sets," many contain sprite-like graphics, fonts, and tile elements useful for game development.

#### C64 Preservation Project (Internet Archive)
- **URL:** https://archive.org/details/C64_Preservation_Project_10th_Anniversary_Collection
- **Content:** Massive collection of preserved C64 disk images
- **Format:** D64/G64 disk images for emulators
- **Usage:** Extract sprites using sprite ripper tools (see Tools section)
- **License:** Preservation archive - respect original copyrights
- **Notes:** Not pre-extracted sprites, but the largest collection of original C64 software. Use with VICE emulator and sprite extraction tools.

#### OpenGameArt - C64 Tag
- **URL:** https://opengameart.org/art-search?keys=c64
- **Content:** Community-created assets, some C64-specific
- **Format:** Various (PNG, native formats)
- **License:** Varies per asset - check individual licenses (many CC0, CC-BY)
- **Notes:** Smaller C64-specific collection, but assets are explicitly licensed for reuse. Good for original work without copyright concerns.

#### itch.io - Commodore 64 Game Assets
- **URL:** https://itch.io/game-assets/free/tag-commodore-64
- **Content:** C64-styled pixel art assets from indie creators
- **Notable Packs:**
  - Nb Pixel Font Bundle
  - Free Pixel Font Bundle
  - The Game Creator's Pack
  - 8x8 dungeon tilesets with player and enemy sprites
- **Format:** PNG sprite sheets, some native formats
- **License:** Varies - many free for commercial use
- **Notes:** Modern creations in C64 style. Often higher quality and better organized than ripped assets. Explicit licensing.

---

### Secondary Sources

#### Lemon64 Forums
- **URL:** https://www.lemon64.com/forum/
- **Content:** Community discussions, shared resources, sprite ripping tutorials
- **Notes:** Active community. Search for "sprite" threads. Members sometimes share personal collections.

#### CSDb (Commodore Scene Database)
- **URL:** https://csdb.dk/
- **Content:** Demo scene productions, including graphics
- **Format:** Various C64 native formats
- **Notes:** Demo graphics are often cutting-edge for the platform. Good for studying advanced techniques. Most demos include sprite work.

#### C64 Sprite Gallery by Jimmi
- **URL:** Referenced in Lemon64 forums (http://www.jimmi.dk/)
- **Content:** Memory dumps and sprite rips from classic games including IK+
- **Notes:** May be offline - check Internet Archive Wayback Machine

---

### Sprite Extraction Tools

These tools let you extract sprites from existing C64 games/demos:

| Tool | Platform | Description |
|------|----------|-------------|
| **SpritePad** | Windows | View, edit, extract sprites from C64 files |
| **ROmlister/Romset tools** | Various | Extract graphics from disk images |
| **VICE Monitor** | Cross-platform | Memory dumps for manual sprite extraction |
| **Sprite Ripper (StudioX64)** | Windows | Automatic sprite detection and extraction |

---

### Working with Found Sprites

#### Format Considerations

C64 sprites are 63 bytes each (24Ã—21 pixels, 3 bytes per row):
```
Byte layout:
Row 0:  byte0, byte1, byte2  (24 pixels)
Row 1:  byte3, byte4, byte5
...
Row 20: byte60, byte61, byte62
```

#### Color Modes

- **Hi-res sprites:** 1 color + transparent (24Ã—21 effective pixels)
- **Multicolor sprites:** 3 colors + transparent (12Ã—21 effective pixels, double-wide pixels)

#### Modification Tips

1. **Palette swapping:** Change sprite color registers without modifying data
2. **Horizontal flip:** Mirror bytes and bit-reverse (code can do this at runtime)
3. **Combining:** Use multiple sprites overlaid for more colors
4. **Animation extension:** Add interpolated frames between existing keyframes

---

### Legal Considerations

| Source Type | Usage Guidance |
|-------------|----------------|
| **Ripped from commercial games** | Study, learn, modify substantially. Don't use verbatim in released games. |
| **Demo scene graphics** | Often okay with credit. Check with creators or scene conventions. |
| **CC0 / Public Domain** | Use freely, no restrictions |
| **CC-BY licensed** | Use with attribution |
| **Original creations (itch.io, OpenGameArt)** | Check individual license |

**Best practice for our project:** Use found sprites as *references* and *starting points*. Modify substantially or use them to understand design patterns, then create original variations.

---

## Character Sets / Fonts

### Primary Sources

#### Code-Cop Character Set Gallery
- **URL:** https://home-2002.code-cop.org/c64/
- **Content:** 615 character sets from demos, games, and user creations
- **Format:** Original C64 charset format (2KB per complete set)
- **Notes:** Largest known collection of C64 charsets. Includes fonts, graphics tiles, and decorative sets.

#### Style64 C64 Fonts
- **URL:** https://style64.org/c64-truetype
- **Content:** TrueType versions of classic C64 fonts
- **Format:** TTF (for design work), plus original C64 formats
- **Notes:** Useful for mockups and documentation, not directly for C64 code.

#### CSDb - Character Set Releases
- **URL:** https://csdb.dk/ (search "charset" or "font")
- **Content:** Custom charsets from demo scene
- **Format:** Native C64 formats
- **Notes:** Often includes innovative designs not found elsewhere.

---

## Background Graphics / Artwork

### Primary Sources

#### CSDb Graphics Section
- **URL:** https://csdb.dk/browse/?type=graphics
- **Content:** Thousands of C64 graphics including:
  - NUFLI/FLI high-color images
  - Koala format paintings
  - AFLI artwork
  - Multicolor bitmaps
- **Format:** Various native C64 formats
- **Notes:** The definitive source for high-quality C64 artwork. Many can be studied for technique or used in cutscenes.

#### C64 Pixel Art Gallery (Code-Cop)
- **URL:** https://home-2002.code-cop.org/c64/
- **Content:** 1200+ pictures from 1983 to present
- **Format:** Various
- **Notes:** Historical collection showing evolution of C64 art styles.

#### Abyss Connection Gallery
- **URL:** https://abyss-connection.net/
- **Content:** High-quality NUFLI and FLI artwork
- **Notes:** Some of the best C64 artwork ever created. Study for cutscene inspiration.

---

## Tilesets

### Primary Sources

#### OpenGameArt - Tileset Tag + Retro/8-bit
- **URL:** https://opengameart.org/art-search?keys=tileset+8-bit
- **Content:** Platform tiles, dungeon tiles, terrain sets
- **License:** Various open licenses
- **Notes:** Not C64-native but easily adaptable to C64 constraints.

#### itch.io - Retro Tilesets
- **URL:** https://itch.io/game-assets/tag-tileset/tag-retro
- **Content:** Modern pixel art tilesets in retro style
- **License:** Various - check individual listings
- **Notes:** May need palette/resolution adjustment for C64.

#### Ripped Game Tilesets
- **Source:** Spriters Resource + manual extraction from disk images
- **Notable Games for Tiles:**
  - Creatures series (detailed platform tiles)
  - Turrican (varied environments)
  - Mayhem in Monsterland (colorful, optimized)
  - The Great Giana Sisters (classic platformer tiles)

---

## Sound Effects

Sound effects on the C64 are typically created using the SID chip's synthesis capabilities or through sample playback on C64 Ultimate hardware.

---

### SID-Based Sound Effect Collections

#### CSDb Sound Effect Releases
- **URL:** https://csdb.dk/ (search "sound effects" or "sfx")
- **Content:** Standalone sound effect collections and effects embedded in demos/games
- **Format:** Assembly source, PRG files, or documented SID register sequences
- **Notable Releases:**
  - Various "SFX" tagged releases containing game-ready effects
  - Demo scene productions often include innovative sound design
- **License:** Varies; demo scene releases typically free with credit
- **Notes:** Search for "sfx", "sound effects", or browse releases tagged appropriately. Quality and documentation vary significantly.

#### GoatTracker Instrument Collections
- **URL:** Distributed with GoatTracker and community forums
- **Content:** .ins instrument files that can be used as sound effects
- **Format:** GoatTracker .ins format
- **Categories Available:**
  - Percussion/drums
  - Laser/zap effects
  - Explosion textures
  - UI blips and bleeps
- **License:** Generally free to use
- **Notes:** GoatTracker instruments can be triggered programmatically as one-shot sound effects. The tracker includes example instruments.

#### SID Sound Effect Generators
- **Tool:** Custom SID sound effect editors exist in the scene
- **Examples:**
  - Sound effect routines in Codebase64
  - SFXEDIT and similar tools
- **Approach:** Define ADSR envelope, waveform, and pitch parameters
- **Notes:** Many developers create effects procedurally rather than using pre-made samples.

---

### Sample-Based Sound Effects (C64 Ultimate)

The Ultimate Audio Module enables high-quality sample playback with zero CPU overhead.

#### Freesound.org - 8-bit/Chiptune Tags
- **URL:** https://freesound.org/search/?q=8-bit
- **Content:** Thousands of retro-styled sound effects
- **Format:** WAV, FLAC, MP3 (convert to 8-bit for C64 Ultimate)
- **License:** Varies - many CC0, CC-BY, CC-BY-NC
- **Search Tags:**
  - "8-bit", "chiptune", "retro game"
  - "pixel", "arcade", "vintage game"
- **Notes:** Large collection but requires conversion to 8-bit format suitable for Ultimate Audio Module. Filter by license for commercial use.

#### OpenGameArt - Sound Effects
- **URL:** https://opengameart.org/art-search-advanced?field_art_type_tid[]=13
- **Content:** Game-ready sound effects with clear licensing
- **Format:** WAV, OGG
- **License:** Mostly CC0, CC-BY, or GPL
- **Notable Collections:**
  - "512 Sound Effects (8-bit style)" by SubspaceAudio
  - Various chiptune/retro effect packs
- **Notes:** Explicitly licensed for game use. Good for commercial projects requiring clear rights.

#### Kenney.nl Game Assets
- **URL:** https://kenney.nl/assets?q=audio
- **Content:** Professional quality game audio packs
- **Format:** WAV, OGG
- **License:** CC0 (Public Domain) - free for any use
- **Notable Packs:**
  - Interface sounds
  - Impact sounds
  - Sci-fi effects
- **Notes:** All Kenney assets are CC0 - no attribution required, commercial use allowed. Excellent quality.

#### itch.io - Retro Sound Effect Packs
- **URL:** https://itch.io/game-assets/tag-sound-effects/tag-retro
- **Content:** Curated retro-styled audio packs
- **Format:** WAV
- **License:** Varies - many free for commercial use
- **Notable Packs:**
  - "8-Bit Sound Effects Library"
  - "Retro Game SFX"
  - Various chiptune collections
- **Notes:** Modern creations in retro style. Often well-organized by category.

#### ZapSplat - Retro Category
- **URL:** https://www.zapsplat.com/sound-effect-categories/retro-and-arcade/
- **Content:** Retro and arcade sound effects
- **Format:** WAV, MP3
- **License:** Free with attribution, or paid for attribution-free
- **Notes:** Requires free account. Good variety of classic game sounds.

---

### Converting Samples for C64 Ultimate

For use with the Ultimate Audio Module:

#### Recommended Specifications
| Parameter | Value | Notes |
|-----------|-------|-------|
| **Sample Rate** | 8-22 kHz | 11 kHz is good balance |
| **Bit Depth** | 8-bit | Required for Ultimate Audio |
| **Channels** | Mono | Stereo possible but uses 2 voices |
| **Format** | Raw PCM or WAV | Depends on your player code |

#### Conversion Tools
- **Audacity** (free): Resample, convert bit depth, export raw
- **Sox** (command line): Batch conversion
- **FFmpeg**: Scriptable conversion

#### Basic Audacity Workflow
1. Import source audio
2. Tracks â†’ Resample â†’ 11025 Hz
3. Tracks â†’ Mix â†’ Mix Stereo Down to Mono
4. Effect â†’ Amplify (normalize)
5. File â†’ Export â†’ Other uncompressed â†’ Raw (unsigned 8-bit PCM)

---

### Creating Original SID Sound Effects

#### Quick SID Effect Recipes

**Laser/Zap:**
```
Waveform: Sawtooth or Pulse
ADSR: A=0, D=8, S=0, R=0
Pitch: Start high ($2000+), sweep down rapidly
Duration: 5-10 frames
```

**Explosion:**
```
Waveform: Noise
ADSR: A=0, D=12, S=0, R=8
Filter: Low-pass, sweep cutoff down
Duration: 20-40 frames
```

**Jump:**
```
Waveform: Triangle
ADSR: A=0, D=6, S=0, R=0
Pitch: Start low, sweep up
Duration: 8-12 frames
```

**Coin/Pickup:**
```
Waveform: Pulse (50% duty)
ADSR: A=0, D=4, S=8, R=4
Pitch: Two alternating notes (arpeggio)
Duration: 10-15 frames
```

**Menu Select:**
```
Waveform: Pulse or Triangle
ADSR: A=0, D=2, S=0, R=0
Pitch: Single high note
Duration: 3-5 frames
```

#### Sound Effect Code Structure
```asm
; Basic SFX player structure
sfx_play:
    ; Set voice 3 for SFX (voices 1-2 for music)
    lda #$00
    sta $D412       ; Voice 3 control (gate off)
    
    lda sfx_freq_lo
    sta $D40E       ; Frequency low
    lda sfx_freq_hi
    sta $D40F       ; Frequency high
    
    lda sfx_adsr_ad
    sta $D410       ; Attack/Decay
    lda sfx_adsr_sr
    sta $D411       ; Sustain/Release
    
    lda sfx_waveform
    ora #$01        ; Gate on
    sta $D412       ; Waveform + gate
    rts
```

---

### Sound Effect Libraries & Resources

#### Codebase64 SID Programming
- **URL:** https://codebase64.org/doku.php?id=base:sound
- **Content:** SID programming tutorials and effect routines
- **Includes:**
  - Register documentation
  - Effect algorithms
  - Player code examples

#### SID Known Waveform Combinations
For more complex timbres, combine waveforms:
- Sawtooth + Triangle: Bright, full sound
- Pulse + Noise: Textured, gritty
- Ring modulation: Metallic, bell-like
- Sync: Aggressive, harmonically rich

---

### Legal Considerations for Sound Effects

| Source Type | Personal Use | Non-Commercial | Commercial |
|-------------|--------------|----------------|------------|
| **CC0/Public Domain** | âœ… Free | âœ… Free | âœ… Free |
| **CC-BY** | âœ… Free | âœ… With credit | âœ… With credit |
| **CC-BY-NC** | âœ… Free | âœ… With credit | âŒ Not allowed |
| **Freesound (varies)** | Check license | Check license | Check license |
| **Original SID creations** | âœ… Free | âœ… Free | âœ… Free |

**Best practice:** For production, prefer CC0 sources or create your own effects using generators/trackers.

---

## Music / SID Files

Music is essential to the C64 experience. This section covers sources for original SID files, tracker files for editing, royalty-free music, and options for commissioning original compositions.

---

### Primary SID Archives

#### High Voltage SID Collection (HVSC)
- **URL:** https://hvsc.c64.org/
- **Content:** 50,000+ SID files - the definitive C64 music archive
- **Format:** Native .sid files (PSID/RSID format)
- **Features:**
  - Music from games, demos, intros, and standalone compositions
  - STIL (SID Tune Information List) with composer notes, cover info, trivia
  - Regular updates (currently at version #83)
  - Organized by composer with detailed metadata
- **License:** Copyrighted by original composers; free for personal listening; commercial use requires permission
- **Notes:** The single most important resource for C64 music. Every serious C64 developer should have HVSC downloaded locally.

#### DeepSID
- **URL:** https://deepsid.chordian.net/
- **Content:** Web-based interface to HVSC plus recent CSDb releases
- **Features:**
  - Multiple JavaScript-based SID emulators (including reSID via WebAssembly)
  - Integration with CSDb for newest releases
  - Composer profiles and statistics
  - STIL information display
  - Real hardware playback support (USBSID-Pico)
- **License:** Interface free to use; music copyright per HVSC
- **Notes:** Excellent for browsing and discovering music before downloading. Continuously updated with new features.

#### CSDb Music Releases
- **URL:** https://csdb.dk/ (browse by release type: Music)
- **Content:** Contemporary SID compositions from the demo scene
- **Format:** .sid files, .prg files, disk images
- **Features:**
  - New music released regularly by active composers
  - Competition entries from demo parties
  - Often includes source files (.sng for GoatTracker, etc.)
  - Ratings and comments from community
- **License:** Varies; demo scene music often free to use with credit
- **Notes:** Best source for cutting-edge SID techniques and modern compositions. Many active composers can be contacted here.

#### Stone Oakvalley's Authentic SID Collection (SOASC=)
- **URL:** Referenced via ExoticA and HVSC links
- **Content:** Entire HVSC recorded as MP3s from real C64 hardware
- **Format:** MP3 audio files
- **Notes:** Useful for listening without SID player software, though quality varies. Not for game development use (just audio recordings).

---

### High-Quality Hardware Recordings

#### Ultimate SID Collection
- **URL:** https://ultimatesid.dk/
- **Content:** 256 curated SID tunes recorded from real C64/SID hardware
- **Format:** High-fidelity audio recordings (mastered, normalized)
- **Features:**
  - Each tune recorded with carefully selected C64/SID chip combination
  - Many recordings approved by original composers
  - Professional mastering by Holger Lagerfeldt
  - Detailed documentation of recording process
- **License:** Free download; tunes may NOT be used commercially (personal listening only)
- **Notes:** Reference-quality recordings for understanding how SID should sound. Excellent for A/B testing emulation accuracy.

#### Project Galway (via C64Audio)
- **URL:** https://c64audio.com/
- **Content:** All Martin Galway tunes recorded from his original SID chip
- **Format:** Audio recordings
- **Notes:** Historical significance - recorded from the exact chip Galway composed on.

---

### Tracker File Sources (Editable Music)

#### GoatTracker Song Files (.sng)
- **URL:** https://sourceforge.net/projects/goattracker2/
- **Additional:** http://tnd64.unikat.sk/download_music.html (Richard Bayliss collection)
- **Content:** Editable song files for GoatTracker tracker
- **Format:** .sng files
- **Features:**
  - Can be loaded, edited, and re-exported
  - Includes instrument definitions
  - Examples included with GoatTracker download
- **License:** Varies by file; many composers allow use with credit
- **Notes:** GoatTracker is the most popular cross-platform SID tracker. Learning to edit .sng files enables music customization.

#### SID-Wizard Files
- **URL:** http://hermit.sidrip.com/ (SID-Wizard homepage)
- **Content:** Editable song files for SID-Wizard tracker
- **Format:** Native SID-Wizard format
- **Features:**
  - Runs on actual C64 or emulator
  - Supports up to 3 SIDs
  - Built-in MIDI import capability
- **Notes:** More authentic C64 experience than GoatTracker; steeper learning curve.

#### The New Dimension Music Collection
- **URL:** http://tnd64.unikat.sk/download_music.html
- **Content:** Extensive collection of Richard Bayliss compositions
- **Format:** .d64 disk images, .prg files, GoatTracker .sng files
- **Features:**
  - Hundreds of original tunes
  - Multiple music editors represented (DMC, GoatTracker)
  - Free to use with credit
- **License:** Free to use in programs with composer credit
- **Notes:** Generous licensing makes this excellent for homebrew projects.

---

### SID Remix Collections

#### Remix.Kwed.Org (RKO)
- **URL:** https://remix.kwed.org/
- **Content:** 5,000+ MP3 remixes of C64 SID tunes
- **Format:** MP3 audio
- **Features:**
  - Modern arrangements of classic SID music
  - Rating and voting system
  - Annual torrent archives of all releases
  - Active community with regular new submissions
- **License:** Free for personal use; public use requires artist permission; original SID copyright still applies
- **Notes:** NOT for direct game use (these are audio remixes, not SID files), but excellent for inspiration and reference.

#### Remix64 Community
- **URL:** https://remix64.com/
- **Content:** Community hub for C64/Amiga remix scene
- **Features:**
  - News, interviews, reviews
  - Links to RKO and AmigaRemix
  - Community forums
  - Information about Back in Time events
- **Notes:** Good for connecting with remix artists who might create custom work.

---

### Royalty-Free SID-Style Music

For projects requiring clear commercial licensing:

#### PlayOnLoop - SID Category
- **URL:** https://www.playonloop.com/royalty-free-music-style/sid/
- **Content:** SID-style chiptune loops
- **Format:** Audio loops (WAV, MP3)
- **License:** Royalty-free with purchase; free versions with attribution
- **Notes:** Not authentic SID but styled to sound similar. Useful for non-C64 projects needing that aesthetic.

#### Silverman Sound
- **URL:** https://www.silvermansound.com/ (search "SID" or "C64")
- **Content:** Chiptune tracks including SID-style
- **Format:** Audio files
- **License:** Creative Commons (free with attribution) or Pro License (commercial)
- **Notes:** Quality varies; good for background use.

#### Bedroom Producers Blog - C64 Synthesizer Sessions
- **URL:** https://bedroomproducersblog.com/2012/03/13/commodore-64-synthesizer-sessions-part-1-free-sample-pack/
- **Content:** Sample packs recorded from real C64/SID via MSSIAH
- **Format:** WAV samples
- **License:** 100% royalty-free, including commercial use
- **Notes:** These are SID instrument samples, not complete songs. Excellent for music production where you want authentic SID sounds.

---

### Commissioning Original SID Music

For custom compositions, several options exist:

#### Fiverr SID Composers
- **URL:** https://www.fiverr.com/ (search "SID music" or "C64 chiptune")
- **Example:** Beatscribe offers authentic C64 SID compositions from $60
- **Features:**
  - Custom compositions to specification
  - Can deliver in actual .sid format
  - Various price points and turnaround times
- **Notes:** Quality varies significantly. Check portfolios and reviews carefully. Clarify whether you need actual .sid files or just "SID-style" audio.

#### C64Audio / Chris Abbott
- **URL:** https://c64audio.com/
- **Contact:** Through website
- **Services:**
  - Publishing and licensing for classic SID composers
  - Can facilitate contact with original composers
  - Advice on licensing existing music
- **Notes:** The authoritative source for commercial licensing of classic SID music. Contact Chris Abbott for any commercial use questions.

#### CSDb / Lemon64 Forums
- **URLs:** https://csdb.dk/ | https://www.lemon64.com/forum/
- **Approach:** Post in forums asking for composer collaboration
- **Notes:** Many active SID composers in these communities. Demo scene etiquette: be respectful, offer fair compensation or credit, and understand the scene's culture.

#### Scene Composers (Direct Contact)
Many composers in HVSC can be contacted through:
- CSDb profiles
- Remix64 community
- Twitter/X (many scene members active)
- Demo party attendance

**Tip:** Approach composers professionally with:
- Clear project description
- Specific requirements (length, style, mood)
- Fair compensation offer or prominent credit
- Timeline expectations

---

### Working with SID Files

#### SID File Formats

| Format | Description | Use Case |
|--------|-------------|----------|
| **.sid (PSID)** | Standard SID format with init/play addresses | Most compatible, works in all players |
| **.sid (RSID)** | Real SID - requires actual C64 emulation | Some advanced tunes, digi samples |
| **.prg** | Native C64 executable | Direct use on C64/emulator |
| **.sng** | GoatTracker song file | Editing, customization |

#### Extracting Music for Game Use

To use HVSC music in your C64 game:

1. **Find the .sid file** in HVSC
2. **Check the init/play addresses** (in SID header)
3. **Use a SID-to-PRG converter** or extract the player code
4. **Integrate with your game's IRQ handler**

Tools for extraction:
- **PSID64** - Converts .sid to standalone .prg
- **SIDDump** - Extracts register writes for analysis
- **GoatTracker** - Can import some SID files for editing

#### Multi-SID Considerations (C64 Ultimate)

For Ultimate 64's 8-SID capability:
- Most HVSC music is single-SID
- Stereo SID tunes (2-SID) are available but less common
- For 4-8 SID arrangements, you'll likely need custom compositions
- GoatTracker Stereo supports 2-SID editing

---

### Legal Considerations for SID Music

| Source Type | Personal Use | Non-Commercial Game | Commercial Game |
|-------------|--------------|---------------------|-----------------|
| **HVSC (game music)** | âœ… Free | âš ï¸ Contact composer/publisher | âš ï¸ Contact C64Audio for licensing |
| **HVSC (demo music)** | âœ… Free | âœ… Usually OK with credit | âš ï¸ Contact composer |
| **CSDb releases** | âœ… Free | âœ… Usually OK with credit | âš ï¸ Contact composer |
| **TND Collection** | âœ… Free | âœ… Free with credit | âš ï¸ Contact Richard Bayliss |
| **Commissioned work** | Per contract | Per contract | Per contract |
| **Royalty-free libraries** | Per license | Per license | âœ… With purchase |

**Key Points:**
- Non-commercial use with credit is generally tolerated/encouraged in the scene
- Commercial use almost always requires explicit permission
- Many original game publishers are defunct; rights often reverted to composers
- C64Audio (Chris Abbott) represents many classic composers for licensing
- When in doubt, ask - the scene is generally friendly to sincere inquiries

---

### Recommended Workflow

1. **For prototyping:** Use HVSC music freely while developing
2. **For homebrew/freeware:** Contact composer, offer credit, usually approved
3. **For commercial release:** 
   - Option A: Commission original music
   - Option B: Contact C64Audio for licensing existing music
   - Option C: Use royalty-free sources
4. **For best results:** Build relationship with active scene composer

---

### External Resources

| Resource | URL | Purpose |
|----------|-----|---------|
| HVSC | https://hvsc.c64.org/ | Primary SID archive |
| DeepSID | https://deepsid.chordian.net/ | Web-based SID player |
| CSDb | https://csdb.dk/ | Scene releases, composer contacts |
| Remix.Kwed.Org | https://remix.kwed.org/ | SID remixes |
| Remix64 | https://remix64.com/ | Community hub |
| C64Audio | https://c64audio.com/ | Commercial licensing |
| GoatTracker | https://sourceforge.net/projects/goattracker2/ | SID composition tool |
| Lemon64 Music | https://www.lemon64.com/music/ | Integrated SID player |
| SLAY Radio | https://www.slayradio.org/ | C64 remix streaming radio |

---

## Code Libraries

### Wiki / Code Snippet Collections

#### Codebase64
- **URL:** https://codebase64.org/
- **Content:** Comprehensive wiki with demo coding tutorials, assembly routines, and techniques
- **Format:** Assembly source code (various assembler syntaxes)
- **Notable Sections:**
  - Demo coding tutorials (raster effects, sprite multiplexing)
  - VIC-II programming techniques
  - SID programming and music players
  - Math routines (multiplication, division, sine tables)
  - Memory management and optimization tricks
- **License:** Community contributions, varies per routine
- **Notes:** The definitive C64 programming wiki. Essential reference for demo effects and low-level techniques.

---

### Assembly Libraries

#### c64lib (Kick Assembler)
- **URL:** https://c64lib.github.io/
- **GitHub:** https://github.com/c64lib
- **Content:** Modern, namespace-based macro library for Kick Assembler
- **Components:**
  - **chipset:** VIC-II and CIA register definitions and macros
  - **common:** Utility functions and common operations
  - **text:** Text mode routines (standard, extended, multicolor)
  - **copper64:** Raster interrupt handling (inspired by Amiga Copper)
  - **magic-desk-crt:** Cartridge bootstrapping and loading
- **Build System:** Gradle plugin for retro assembly projects
- **License:** Open source
- **Notes:** Well-documented, professionally structured. Excellent for larger projects requiring code organization.

#### CityXen C64 Programming Library
- **URL:** https://github.com/cityxen/Commodore64_Programming
- **Content:** Kick Assembler library with examples
- **Format:** Kick Assembler source
- **Notes:** Good collection of practical examples alongside library code.

#### C64 Assembly Examples (wizofwor)
- **URL:** https://github.com/wizofwor/C64-assembly-examples
- **Content:** Simple 6510 assembly examples including:
  - IRQ handling
  - Simple sprite multiplexer
  - Raster bar effects
  - Joystick reading
  - SID music playback from BASIC
- **Format:** Various assembler syntaxes
- **License:** Open source
- **Notes:** Great learning resource with working, commented examples.

---

### C Compilers & Libraries

#### Oscar64
- **URL:** https://github.com/drmortalwombat/oscar64
- **Content:** Optimizing C99/C++ cross-compiler for 6502
- **Features:**
  - C99 standard with C++ features (variadic templates, lambdas)
  - Aggressive optimization (-O2, -O3)
  - Native C64 headers: `<c64/vic.h>`, `<c64/sid.h>`, `<c64/cia.h>`, `<c64/sprites.h>`, `<c64/rasterirq.h>`
  - REU support with `-tm=reu` target mode
  - Inline assembly support
  - Disk overlays and banked cartridge support
- **Performance:** 418 Dhrystone V2.2 iterations/second with -O3
- **Platforms:** Windows, macOS, Linux
- **License:** Open source
- **Notes:** Our recommended C compiler. Excellent code generation and active development.

#### cc65
- **URL:** https://cc65.github.io/
- **GitHub:** https://github.com/cc65/cc65
- **Content:** Established C cross-compiler for 6502 systems
- **C64-Specific Headers:**
  - `<c64.h>` - C64-specific definitions
  - `<joystick.h>` - Joystick input handling
  - `<mouse.h>` - Mouse/paddle support
  - `<conio.h>` - Console I/O
  - `<peekpoke.h>` - Memory access macros
- **Additional Libraries:**
  - TGI (Tiny Graphics Interface)
  - Sprite handling examples
  - VIC-II register access
- **License:** Open source (zlib license)
- **Notes:** Mature, widely used. Large existing codebase and community support.

---

### Ultimate II+ / Ultimate 64 Libraries

#### Ultimate II+ DOS Library (cc65)
- **URL:** https://github.com/xlar54/ultimateii-dos-lib
- **Content:** cc65 library for Ultimate II+ cartridge functions
- **Features:**
  - DOS operations (file access, directory listing)
  - Network functions (TCP/IP, HTTP)
  - UCI (Ultimate Command Interface) access
  - REU operations
- **Examples Included:**
  - u-term (terminal application)
  - u-chat (network chat)
  - File browser utilities
- **License:** Open source
- **Notes:** Essential for games targeting Ultimate hardware with network/storage features.

#### UBoot64
- **URL:** https://github.com/xahmol/UBoot64
- **Content:** Boot menu and utilities for Ultimate II+
- **Notes:** Reference implementation for Ultimate-specific functionality.

---

### Sprite Multiplexer Implementations

Sprite multiplexing allows displaying more than 8 sprites by reprogramming sprite registers during display.

#### Cadaver's Sprite Multiplexer
- **URL:** https://cadaver.github.io/rants/sprite.html
- **Content:** Reference implementation with detailed explanation
- **Features:**
  - Ocean algorithm (continuous insertion sort)
  - Efficient Y-coordinate sorting
  - IRQ-based sprite switching
- **Format:** Assembly (multiple syntaxes available)
- **Notes:** The classic reference. Explains the theory and provides working code.

#### C64 Multiplexer C Library
- **URL:** https://github.com/Fabrizio-Caruso/C64_Multiplexer_C_LIB
- **Content:** C-callable sprite multiplexer
- **Features:**
  - Up to 26-36 monochromatic sprites
  - Sine scroller demos
  - Multicolor and expand flag support
  - SID music integration
- **License:** Open source
- **Notes:** Useful for C-based game development requiring many sprites.

#### Additional Multiplexer Implementations
| Repository | Notes |
|------------|-------|
| github.com/zendar/spritemultiplexer | Kick Assembler implementation |
| github.com/wbovela/multiplexer | Assembly with documentation |
| Various Codebase64 routines | Multiple approaches documented |

---

### REU (RAM Expansion Unit) Libraries

For C64 Ultimate development with 16MB REU.

#### REU Programming Basics
- **Registers:** $DF00-$DF0A control DMA transfers
- **Operations:**
  - STASH: C64 â†’ REU (command $90)
  - FETCH: REU â†’ C64 (command $91)
  - SWAP: Exchange data (command $92)
  - VERIFY: Compare data (command $93)
- **Transfer Speed:** ~1MB/second via DMA

#### XC=BASIC REU Extension
- **URL:** https://github.com/locodarwin/xcb-ext-reu
- **Content:** REU operations for XC=BASIC language
- **Notes:** High-level REU access for BASIC programmers.

#### super-reu (FPGA Implementation)
- **URL:** https://github.com/zeldin/super-reu
- **Content:** FPGA-based REU with DMA engine
- **Documentation:** Detailed porting guide for hardware implementers
- **Notes:** Reference for understanding REU internals; includes MMC64 support.

#### RAD Expansion Unit
- **URL:** https://github.com/frntc/RAD
- **Content:** Raspberry Pi-based REU emulator
- **Capacity:** Up to 16MB
- **Notes:** Alternative REU implementation for testing/development.

---

### Music Players & Sound Libraries

#### GoatTracker Player Routines
- **Source:** Exported with GoatTracker saves
- **Format:** Relocatable assembly
- **Features:** Optimized SID playback, minimal CPU usage
- **Notes:** Standard choice for game music. Player code included with each exported song.

#### SID-Wizard Player
- **Source:** Included with SID-Wizard tracker
- **Features:** 3-SID support, MIDI integration
- **Notes:** Alternative to GoatTracker with different workflow.

---

### Utility Routines & Algorithms

#### Math Libraries (Codebase64)
- Fast multiplication (lookup tables)
- Division routines
- Sine/cosine tables (256-byte, 512-byte variants)
- Square root approximations
- Random number generators

#### Memory Operations
- Fast memory copy/fill
- Screen clearing routines
- Character set copying
- Bitmap operations

#### Input Handling
- Joystick reading (port 1 and 2)
- Keyboard scanning
- Debouncing routines

---

### Example Projects & Reference Implementations

These complete projects demonstrate proper library usage:

| Project | URL | Description |
|---------|-----|-------------|
| **Blue Vessel** | github.com/maciejmalecki/bluevessel | C64 intro using Copper64 library |
| **T-Rex 64** | github.com/maciejmalecki/trex64 | Side-scrolling game with multiplexing |
| **Ozmoo** | github.com/johanberntsson/ozmoo | Z-machine interpreter (REU usage) |

---

### Development Environment Tools

#### Sublime Text - Kick Assembler Package
- **URL:** https://packagecontrol.io/packages/Kick%20Assembler%20(C64)
- **Features:**
  - Syntax highlighting
  - Build system integration
  - VICE/C64Debugger launch
  - Tooltip help for opcodes, VIC/SID registers
- **Platforms:** Windows, macOS, Linux

#### VS Code Extensions
- Search "C64" or "6502" in VS Code marketplace
- Multiple syntax highlighting and build task options available

---

### Quick Reference: Library Selection Guide

| Need | Recommended Library |
|------|---------------------|
| **C development** | Oscar64 (modern) or cc65 (established) |
| **Assembly macros** | c64lib for Kick Assembler |
| **Sprite multiplexing** | Cadaver's implementation or C64_Multiplexer_C_LIB |
| **REU operations** | Custom routines based on Codebase64 examples |
| **Ultimate II+ features** | ultimateii-dos-lib |
| **SID music playback** | GoatTracker exported player |
| **Demo effects** | Codebase64 tutorials and routines |

---

## Tools

*(Section placeholder - to be expanded in future updates)*

### Categories to Document
- Sprite editors (SpritePad, Spritemate)
- Character editors (CharPad)
- Graphics converters (Project One, NUFLI converter)
- Map editors
- Sound trackers (GoatTracker, SID-Wizard)
- Cross-assemblers (KickAssembler, ACME, 64tass)
- C compilers (Oscar64, KickC)
- Emulators (VICE)

---

## Version History

| Date | Changes |
|------|---------|
| Dec 2025 | Added comprehensive Sound Effects and Music/SID Files sections |
| Dec 2025 | Added comprehensive Code Libraries section |
| Dec 2025 | Initial document - Sprites section complete, other sections as placeholders |

---

## Contributing

To add new sources to this document:
1. Verify the source is still active/accessible
2. Note the content type, format, and licensing
3. Add practical notes about usage
4. Update the "Last updated" date
