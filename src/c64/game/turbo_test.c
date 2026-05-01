/*
 * turbo_test.c — 48MHz Turbo Mode Proof-of-Concept
 *
 * Build:
 *   & "C:\Program Files\oscar64\bin\oscar64.exe" -O2 -o=build\turbo_test.prg src\c64\game\turbo_test.c
 *
 * Expected visual output on C64U:
 *   - Starts in normal text mode with title "C64 GOLF - TURBO TEST"
 *   - Shows "RENDERING AT 1MHZ..." then renders 5 filled polygons on a
 *     hires bitmap, measuring elapsed CIA timer ticks
 *   - Clears the bitmap
 *   - Shows "RENDERING AT 48MHZ..." then enables 48MHz turbo via $D031,
 *     renders the same 5 polygons again, measures ticks, disables turbo
 *   - Returns to text mode and displays:
 *       1MHZ:  XXXXX TICKS
 *       48MHZ: XXXXX TICKS
 *       SPEEDUP: XXX
 *   - The 48MHz value should be at least 5x smaller (expected 30-48x)
 *   - Display is stable after returning to 1MHz (no corruption)
 *   - Waits for keypress, then returns to BASIC
 *
 * Proves: 48MHz turbo mode activates on C64U, produces measurable
 *         performance improvement for polygon rendering, and display
 *         remains stable after returning to 1MHz.
 *
 * Timer approach: CIA1 Timer A + Timer B cascaded for 32-bit cycle counting.
 *   Timer A: free-running, counts system clock, latch = $FFFF
 *   Timer B: counts Timer A underflows, latch = $FFFF
 *   Elapsed = (0xFFFF - Timer B) * 65536 + (0xFFFF - Timer A)
 *
 * CIA registers used:
 *   $DC04-$DC05  Timer A counter (read) / latch (write)
 *   $DC06-$DC07  Timer B counter (read) / latch (write)
 *   $DC0E        Timer A control (CRA)
 *   $DC0F        Timer B control (CRB)
 *
 * CRA bits: bit 0 = start, bit 3 = one-shot, bit 4 = force load
 * CRB bits: bit 0 = start, bit 4 = force load, bits 6-5 = input
 *           (10 = count Timer A underflows)
 */

#include <c64/vic.h>
#include <c64/cia.h>
#include <c64/memmap.h>
#include <gfx/vector3d.h>
#include <gfx/bitmap.h>
#include <conio.h>
#include <string.h>

/* ------------------------------------------------------------------
 * Memory layout for hires bitmap
 * Hires render uses VIC bank 1 (0x4000-0x7FFF).
 * Bitmap at 0x6000, screen RAM at 0x4000.
 *
 * Do not use 0x2000 for this test. The linked Oscar64 program extends
 * past 0x2000 once the 3D/bitmap helpers are included, so clearing the
 * bitmap there overwrites live code and drops back to BASIC.
 * ------------------------------------------------------------------ */
#define BITMAP_BASE        ((char *)0x6000)
#define HIRES_SCREEN_BASE  ((char *)0x4000)
#define TEXT_SCREEN_BASE   ((char *)0x0400)

/* ------------------------------------------------------------------
 * C64 Ultimate turbo register
 * ------------------------------------------------------------------ */
#define TURBO_REG    (*(volatile char *)0xD031)

/* ------------------------------------------------------------------
 * Fill patterns (8 bytes each, tiled vertically)
 * ------------------------------------------------------------------ */

/* Solid fill */
static const char pat_solid[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

/* Dithered pattern */
static const char pat_dither[8] = {
    0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55
};

/* Horizontal stripe pattern */
static const char pat_hstripe[8] = {
    0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00
};

/* Dot pattern */
static const char pat_dots[8] = {
    0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00
};

/* Dense fill */
static const char pat_dense[8] = {
    0xff, 0xaa, 0xff, 0x55, 0xff, 0xaa, 0xff, 0x55
};

/* ------------------------------------------------------------------
 * Polygon definition — 5 terrain polygons
 * ------------------------------------------------------------------ */
#define MAX_VERTS 6
#define NUM_POLYS 5

struct Polygon3D {
    Vector3       verts[MAX_VERTS];
    char          num_verts;
    const char *  pattern;
    float         avg_depth;
};

static struct Polygon3D polys[NUM_POLYS];

/* Sorting indices for painter's algorithm */
static char sort_order[NUM_POLYS];

/* ------------------------------------------------------------------
 * Build a look-at view matrix manually.
 * (Workaround for mat4_make_view bug in Oscar64 v1.32.271)
 * ------------------------------------------------------------------ */
static void build_view_matrix(Matrix4 * m, const Vector3 * pos,
                              const Vector3 * target, const Vector3 * up)
{
    Vector3 fwd, right, rup;

    vec3_diff(&fwd, target, pos);
    vec3_norm(&fwd);

    vec3_xmul(&right, up, &fwd);
    vec3_norm(&right);

    vec3_xmul(&rup, &fwd, &right);

    m->m[ 0] = right.v[0];
    m->m[ 1] = rup.v[0];
    m->m[ 2] = fwd.v[0];
    m->m[ 3] = 0.0;

    m->m[ 4] = right.v[1];
    m->m[ 5] = rup.v[1];
    m->m[ 6] = fwd.v[1];
    m->m[ 7] = 0.0;

    m->m[ 8] = right.v[2];
    m->m[ 9] = rup.v[2];
    m->m[10] = fwd.v[2];
    m->m[11] = 0.0;

    m->m[12] = -(right.v[0] * pos->v[0] + right.v[1] * pos->v[1] + right.v[2] * pos->v[2]);
    m->m[13] = -(rup.v[0] * pos->v[0] + rup.v[1] * pos->v[1] + rup.v[2] * pos->v[2]);
    m->m[14] = -(fwd.v[0] * pos->v[0] + fwd.v[1] * pos->v[1] + fwd.v[2] * pos->v[2]);
    m->m[15] = 1.0;
}

/* ------------------------------------------------------------------
 * Initialize 5 terrain polygons in 3D world space
 * ------------------------------------------------------------------ */
static void init_polygons(void)
{
    /* POLYGON 0: ROUGH (background, furthest, Z=14..22) */
    polys[0].num_verts = 4;
    vec3_set(&polys[0].verts[0], -8.0, 0.0, 14.0);
    vec3_set(&polys[0].verts[1],  8.0, 0.0, 14.0);
    vec3_set(&polys[0].verts[2],  8.0, 0.0, 22.0);
    vec3_set(&polys[0].verts[3], -8.0, 0.0, 22.0);
    polys[0].pattern = pat_dither;

    /* POLYGON 1: FAIRWAY (middle depth, Z=10..20) */
    polys[1].num_verts = 4;
    vec3_set(&polys[1].verts[0], -2.0, 0.0, 10.0);
    vec3_set(&polys[1].verts[1],  2.0, 0.0, 10.0);
    vec3_set(&polys[1].verts[2],  3.0, 0.0, 20.0);
    vec3_set(&polys[1].verts[3], -3.0, 0.0, 20.0);
    polys[1].pattern = pat_solid;

    /* POLYGON 2: WATER HAZARD (left side, Z=12..16) */
    polys[2].num_verts = 4;
    vec3_set(&polys[2].verts[0], -6.0, 0.0, 12.0);
    vec3_set(&polys[2].verts[1], -3.0, 0.0, 12.0);
    vec3_set(&polys[2].verts[2], -3.5, 0.0, 16.0);
    vec3_set(&polys[2].verts[3], -5.5, 0.0, 16.0);
    polys[2].pattern = pat_hstripe;

    /* POLYGON 3: BUNKER (right side, Z=13..16) */
    polys[3].num_verts = 5;
    vec3_set(&polys[3].verts[0],  3.0, 0.0, 13.0);
    vec3_set(&polys[3].verts[1],  5.0, 0.0, 13.5);
    vec3_set(&polys[3].verts[2],  5.5, 0.0, 15.0);
    vec3_set(&polys[3].verts[3],  4.5, 0.0, 16.0);
    vec3_set(&polys[3].verts[4],  3.0, 0.0, 15.5);
    polys[3].pattern = pat_dots;

    /* POLYGON 4: GREEN (overlaps fairway, Z=10..13) */
    polys[4].num_verts = 6;
    vec3_set(&polys[4].verts[0], -1.5, 0.0, 10.0);
    vec3_set(&polys[4].verts[1],  0.0, 0.0,  9.5);
    vec3_set(&polys[4].verts[2],  1.5, 0.0, 10.0);
    vec3_set(&polys[4].verts[3],  2.0, 0.0, 12.0);
    vec3_set(&polys[4].verts[4],  0.0, 0.0, 13.0);
    vec3_set(&polys[4].verts[5], -2.0, 0.0, 12.0);
    polys[4].pattern = pat_dense;
}

/* ------------------------------------------------------------------
 * Sort polygons back-to-front (painter's algorithm)
 * ------------------------------------------------------------------ */
static void sort_back_to_front(void)
{
    char i, j;

    for (i = 0; i < NUM_POLYS; i++)
        sort_order[i] = i;

    for (i = 1; i < NUM_POLYS; i++)
    {
        char key = sort_order[i];
        float key_depth = polys[key].avg_depth;
        j = i - 1;
        while (j >= 0 && polys[sort_order[j]].avg_depth < key_depth)
        {
            sort_order[j + 1] = sort_order[j];
            j--;
        }
        sort_order[j + 1] = key;
    }
}

/* ------------------------------------------------------------------
 * Set color RAM for hires bitmap
 * ------------------------------------------------------------------ */
static void set_color_ram(char fg, char bg)
{
    char color = (fg << 4) | bg;
    char * screen = HIRES_SCREEN_BASE;
    int i;
    for (i = 0; i < 1000; i++)
        screen[i] = color;
}

/* ------------------------------------------------------------------
 * Render the full polygon scene: project, sort, fill
 * Returns nothing; the bitmap is filled as a side effect
 * ------------------------------------------------------------------ */
static void render_scene(Bitmap * bm, ClipRect * clip, Matrix4 * vp)
{
    char i, j;
    int sx[MAX_VERTS], sy[MAX_VERTS];

    /* Compute avg depth for each polygon */
    for (i = 0; i < NUM_POLYS; i++)
    {
        float total_z = 0.0;
        for (j = 0; j < polys[i].num_verts; j++)
        {
            Vector3 projected;
            vec3_project(&projected, vp, &polys[i].verts[j]);
            total_z += projected.v[2];
        }
        polys[i].avg_depth = total_z / (float)polys[i].num_verts;
    }

    /* Sort back-to-front */
    sort_back_to_front();

    /* Render polygons */
    for (i = 0; i < NUM_POLYS; i++)
    {
        char pi = sort_order[i];
        struct Polygon3D * p = &polys[pi];

        for (j = 0; j < p->num_verts; j++)
        {
            Vector3 projected;
            vec3_project(&projected, vp, &p->verts[j]);
            sx[j] = (int)((projected.v[0] + 1.0) * 160.0);
            sy[j] = (int)((1.0 - projected.v[1]) * 100.0);
        }

        bm_polygon_fill(bm, clip, sx, sy, p->num_verts, p->pattern);
    }
}

/* ------------------------------------------------------------------
 * Timer: start cascaded 32-bit CIA1 timer
 *
 * Timer A: system clock, continuous, latch = $FFFF
 * Timer B: counts Timer A underflows, continuous, latch = $FFFF
 *
 * CRA: bit 0 = start, bit 4 = force load → $11
 * CRB: bit 0 = start, bit 4 = force load, bit 6 = 1 (count TA) → $51
 * ------------------------------------------------------------------ */
static void timer_start(void)
{
    /* Stop both timers */
    cia1.cra = 0x00;
    cia1.crb = 0x00;

    /* Load latches with maximum value */
    cia1.ta = 0xFFFF;
    cia1.tb = 0xFFFF;

    /* Start Timer B first (counts Timer A underflows) */
    /* CRB: bit 6 = count TA underflows, bit 4 = force load, bit 0 = start */
    cia1.crb = 0x51;

    /* Start Timer A (system clock, force load, continuous) */
    /* CRA: bit 4 = force load, bit 0 = start */
    cia1.cra = 0x11;
}

/* ------------------------------------------------------------------
 * Timer: stop and read elapsed ticks as a 32-bit unsigned long
 *
 * Elapsed = (0xFFFF - tb) * 65536 + (0xFFFF - ta)
 * ------------------------------------------------------------------ */
static unsigned long timer_stop(void)
{
    unsigned int ta_val, tb_val;
    unsigned long elapsed;

    /* Stop Timer A first (stops the clock source for Timer B) */
    cia1.cra = 0x00;
    cia1.crb = 0x00;

    /* Read timer values.
     * Reading the word directly reads both bytes.
     * On CIA, reading high byte latches low byte, but Oscar64
     * reads in little-endian order. Access bytes manually. */
    ta_val = cia1.ta;
    tb_val = cia1.tb;

    /* Elapsed = total ticks counted */
    elapsed = (unsigned long)(0xFFFFu - tb_val) * 65536UL
            + (unsigned long)(0xFFFFu - ta_val);

    return elapsed;
}

/* ------------------------------------------------------------------
 * Convert unsigned long to decimal string
 * (Oscar64 may not have sprintf/ltoa for unsigned long)
 * ------------------------------------------------------------------ */
static char num_buf[12];

static char * ulong_to_str(unsigned long val)
{
    char i = 11;
    num_buf[11] = 0;

    if (val == 0)
    {
        num_buf[10] = '0';
        return &num_buf[10];
    }

    while (val > 0 && i > 0)
    {
        i--;
        num_buf[i] = '0' + (char)(val % 10);
        val /= 10;
    }

    return &num_buf[i];
}

/* ------------------------------------------------------------------
 * Helper: print a string at a given position in text mode
 * ------------------------------------------------------------------ */
static void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s)
    {
        putch(*s);
        s++;
    }
}

/* ------------------------------------------------------------------
 * MAIN
 * ------------------------------------------------------------------ */
int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj, view, vp;
    Vector3 cam_pos, cam_target, cam_up;
    unsigned long ticks_1mhz, ticks_48mhz;
    unsigned long speedup;
    char * str;

    /* ---- Phase 0: Title screen in text mode ---- */
    clrscr();
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;

    textcolor(COLOR_WHITE);
    print_at(9, 1, "C64 GOLF - TURBO TEST");

    textcolor(COLOR_LT_GREY);
    print_at(3, 3, "THIS TEST RENDERS 5 POLYGONS");
    print_at(3, 4, "AT 1MHZ AND 48MHZ, MEASURING");
    print_at(3, 5, "CIA TIMER TICKS FOR EACH.");

    textcolor(COLOR_YELLOW);
    print_at(3, 7, "PRESS ANY KEY TO BEGIN...");
    getch();

    /* ---- Phase 1: Setup 3D scene (same for both renders) ---- */
    init_polygons();

    vec3_set(&cam_pos,    0.0, 6.0, 2.0);
    vec3_set(&cam_target, 0.0, 0.0, 15.0);
    vec3_set(&cam_up,     0.0, 1.0, 0.0);

    build_view_matrix(&view, &cam_pos, &cam_target, &cam_up);
    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    vp = view;
    mat4_mmul(&vp, &proj);

    /* ---- Phase 2: Render at 1MHz (default speed) ---- */

    /* Install memory map trampoline for IRQ compatibility */
    mmap_trampoline();

    /* Switch to hires bitmap mode */
    vic_setmode(VICM_HIRES, HIRES_SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back   = VCOL_BLACK;
    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_color_ram(VCOL_WHITE, VCOL_BLACK);

    clip.left   = 0;
    clip.top    = 0;
    clip.right  = 320;
    clip.bottom = 200;

    /* Measure 1MHz render */
    timer_start();
    render_scene(&bm, &clip, &vp);
    ticks_1mhz = timer_stop();

    /* Brief pause so user can see the 1MHz render */
    vic_waitFrames(60);  /* ~1.2 sec at 50Hz */

    /* ---- Phase 3: Clear bitmap for 48MHz render ---- */
    bm_fill(&bm, 0x00);

    /* ---- Phase 4: Enable 48MHz turbo and render ---- */
    TURBO_REG = 15;   /* Enable 48MHz turbo mode */

    timer_start();
    render_scene(&bm, &clip, &vp);
    ticks_48mhz = timer_stop();

    TURBO_REG = 0;     /* Disable turbo — return to 1MHz */

    /* ---- Phase 5: Display stability check ----
     * Brief pause at 1MHz to confirm display is stable
     * after returning from turbo mode */
    vic_waitFrames(60);  /* ~1.2 sec at 50Hz */

    /* ---- Phase 6: Return to text mode, display results ---- */

    /* Switch back to text mode */
    vic_setmode(VICM_TEXT, TEXT_SCREEN_BASE, (char *)0x1000);
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;

    clrscr();

    /* Title */
    textcolor(COLOR_WHITE);
    print_at(9, 1, "C64 GOLF - TURBO TEST");

    textcolor(COLOR_LT_GREEN);
    print_at(6, 3, "RENDERING COMPLETE!");

    /* Results */
    textcolor(COLOR_CYAN);
    print_at(3, 6, "1MHZ:  ");
    str = ulong_to_str(ticks_1mhz);
    print_at(10, 6, str);
    print_at(10 + (char)strlen(str), 6, " TICKS");

    print_at(3, 8, "48MHZ: ");
    str = ulong_to_str(ticks_48mhz);
    print_at(10, 8, str);
    print_at(10 + (char)strlen(str), 8, " TICKS");

    /* Speedup ratio */
    textcolor(COLOR_YELLOW);
    if (ticks_48mhz > 0)
    {
        speedup = ticks_1mhz / ticks_48mhz;
        print_at(3, 10, "SPEEDUP: ");
        str = ulong_to_str(speedup);
        print_at(12, 10, str);
        print_at(12 + (char)strlen(str), 10, "X");
    }
    else
    {
        print_at(3, 10, "SPEEDUP: INF (48MHZ=0)");
    }

    /* Expected result note */
    textcolor(COLOR_LT_GREY);
    print_at(3, 13, "EXPECTED: 48MHZ AT LEAST 5X");
    print_at(3, 14, "FASTER (TYPICALLY 30-48X)");

    /* Stability confirmation */
    textcolor(COLOR_LT_GREEN);
    print_at(3, 16, "IF YOU CAN READ THIS,");
    print_at(3, 17, "DISPLAY IS STABLE AT 1MHZ.");

    /* Pass/fail indicator */
    textcolor(COLOR_WHITE);
    if (ticks_48mhz > 0 && ticks_1mhz / ticks_48mhz >= 5)
    {
        textcolor(COLOR_LT_GREEN);
        print_at(13, 19, "*** PASS ***");
    }
    else if (ticks_48mhz > 0 && ticks_1mhz > ticks_48mhz)
    {
        textcolor(COLOR_YELLOW);
        print_at(8, 19, "PARTIAL - CHECK RATIO");
    }
    else
    {
        textcolor(COLOR_RED);
        print_at(8, 19, "UNEXPECTED RESULTS");
    }

    /* Prompt */
    textcolor(COLOR_CYAN);
    print_at(12, 22, "PRESS ANY KEY...");
    getch();

    return 0;
}
