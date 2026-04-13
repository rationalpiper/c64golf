# Architecture — C64 Golf Phase 1 Foundation Proofs

## Overview

Phase 1 validates four foundational technical assumptions of the C64 Golf game through isolated proof-of-concept programs. Each proof is a standalone Oscar64 C program compiled to a .prg file for the C64 Ultimate.

## Components

### Test Programs (src/c64/game/)

Each test is a self-contained .c file that compiles independently:

1. **hello_test.c** — Minimal toolchain validation. Sets VIC-II colors, displays text.
2. **polygon_test.c** — 3D math proof. Uses vector3d.h for perspective projection and bitmap.h for filled polygon rendering on hires bitmap.
3. **turbo_test.c** — 48MHz performance proof. Renders polygons at 1MHz and 48MHz, displays CIA timer comparison.
4. **reu_test.c** — REU DMA proof. Stash/fetch round-trip with data integrity verification.

### Oscar64 Libraries Used

| Library | Header | Purpose |
|---------|--------|---------|
| VIC-II access | `<c64/vic.h>` | Screen colors, sprite registers, raster sync |
| Memory mapping | `<c64/memmap.h>` | Bank switching, memory layout |
| 3D math | `<gfx/vector3d.h>` | Vector3, Matrix4, perspective projection, transforms |
| Bitmap drawing | `<gfx/bitmap.h>` | Hires bitmap init, line drawing, polygon fill |
| Console I/O | `<conio.h>` | Text output for labels and results |
| Fixed-point math | `<fixmath.h>` | `lmuldiv16s` for perspective divide (optional) |

### Build Output (build/)

Each .c file compiles to a corresponding .prg file in the build/ directory. Files are independent — no linking between tests.

## Data Flow

```
Oscar64 C source (.c) 
  → Oscar64 compiler (Windows)
    → .prg file (build/)
      → USB stick
        → C64 Ultimate hardware
          → Visual output on screen
```

## Key Technical Details

**Perspective Projection Pipeline (polygon_test):**
1. Define 3D polygon vertices in world space
2. Build view matrix with a manual `build_view_matrix()` helper (do not use `mat4_make_view` in Oscar64 v1.32.271)
3. Build projection matrix with `mat4_make_perspective`
4. Multiply view × projection → combined matrix
5. Project each vertex with `vec3_project`
6. Sort polygons by depth (painter's algorithm — back to front)
7. Fill each polygon with `bm_polygon_fill` into hires bitmap

**Timing Measurement (turbo_test):**
- For longer render spans, use cascaded CIA1 timers (Timer A underflow counted by Timer B) to avoid 16-bit overflow.
- Keep display/reporting logic in 1MHz mode after writing `0` to `$D031`.

**Turbo Mode (turbo_test):**
- Enable: `*(volatile char*)0xD031 = 15;` (48MHz)
- Disable: `*(volatile char*)0xD031 = 0;` (1MHz)
- Must disable before display I/O

**REU DMA (reu_test):**
- Set C64 address ($DF02-$DF03), REU address ($DF04-$DF06), length ($DF07-$DF08)
- Stash: write $90 to $DF01
- Fetch: write $91 to $DF01
- Transfer is instant from CPU perspective (DMA halts CPU during transfer)
