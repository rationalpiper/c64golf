/*
 * polygon_budget_turbo_probe.c - standard-hires polygon redraw budget test
 *
 * Purpose:
 * - Pivot away from AFLI for now.
 * - Measure how many standard-hires bitmap polygons Oscar64 can fill at
 *   normal speed versus C64 Ultimate turbo.
 * - Keep the test visual and memory model simple: no AFLI, no REU, no sprites.
 *
 * Build with Oscar64. On C64 Ultimate, enable U64 Turbo Registers in the menu
 * so writes to $D031 take effect.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0880, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <conio.h>
#include <string.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x4000)
#define TEXT_SCREEN_BASE ((char *)0x0400)
#define TURBO_REG (*(volatile unsigned char *)0xd031)

#define MAX_POLYS 100
#define NUM_TESTS 4
#define PAL_FRAME_TICKS 19656UL

static const unsigned int test_counts[NUM_TESTS] = {
    10, 25, 50, 100
};

static const char pat_solid[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

static const char pat_dither[8] = {
    0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55
};

static const char pat_stripe[8] = {
    0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00
};

static const char pat_dots[8] = {
    0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00
};

static const char * patterns[4] = {
    pat_dither, pat_solid, pat_stripe, pat_dots
};

struct Poly2D {
    int x[4];
    int y[4];
    const char * pattern;
};

static struct Poly2D polys[MAX_POLYS];
static unsigned int normal_frames[NUM_TESTS];
static unsigned int turbo_frames[NUM_TESTS];
static unsigned long normal_ticks[NUM_TESTS];
static unsigned long turbo_ticks[NUM_TESTS];

static char * uint_to_str(unsigned int val)
{
    static char buf[6];
    char i = 5;

    buf[5] = 0;

    if (val == 0)
    {
        buf[4] = '0';
        return &buf[4];
    }

    while (val > 0 && i > 0)
    {
        --i;
        buf[i] = '0' + (char)(val % 10);
        val /= 10;
    }

    return &buf[i];
}

static char * ulong_to_str(unsigned long val)
{
    static char buf[11];
    char i = 10;

    buf[10] = 0;

    if (val == 0)
    {
        buf[9] = '0';
        return &buf[9];
    }

    while (val > 0 && i > 0)
    {
        --i;
        buf[i] = '0' + (char)(val % 10);
        val /= 10;
    }

    return &buf[i];
}

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;

    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = color;
}

static void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s)
        putch(*s++);
}

static void start_cia_timer(void)
{
    *(volatile unsigned char *)0xdc0e = 0x00;
    *(volatile unsigned char *)0xdc0f = 0x00;

    *(volatile unsigned char *)0xdc04 = 0xff;
    *(volatile unsigned char *)0xdc05 = 0xff;
    *(volatile unsigned char *)0xdc06 = 0xff;
    *(volatile unsigned char *)0xdc07 = 0xff;

    /*
     * Timer A counts phi2. Timer B counts Timer A underflows, giving a
     * simple 32-bit elapsed wall-time counter for long polygon fills.
     */
    *(volatile unsigned char *)0xdc0f = 0x51;
    *(volatile unsigned char *)0xdc0e = 0x11;
}

static unsigned long stop_cia_timer(void)
{
    unsigned int a;
    unsigned int b;
    unsigned long ticks;

    *(volatile unsigned char *)0xdc0e = 0x00;
    *(volatile unsigned char *)0xdc0f = 0x00;

    a = *(volatile unsigned char *)0xdc04;
    a |= ((unsigned int)*(volatile unsigned char *)0xdc05) << 8;
    b = *(volatile unsigned char *)0xdc06;
    b |= ((unsigned int)*(volatile unsigned char *)0xdc07) << 8;

    ticks = 65535UL - (unsigned long)a;
    ticks += (65535UL - (unsigned long)b) << 16;

    return ticks;
}

static void init_polys(void)
{
    unsigned int i;

    for (i = 0; i < MAX_POLYS; ++i)
    {
        unsigned int band = i % 20;
        unsigned int row = i / 20;
        int cx = 16 + (int)(band * 14) + (int)((row & 1) * 7);
        int near_y = 190 - (int)(row * 13);
        int far_y = near_y - 16 - (int)(band & 3);
        int near_half = 12 - (int)(row);
        int far_half = 5 + (int)(band & 5);

        if (near_half < 6)
            near_half = 6;
        if (near_y > 194)
            near_y = 194;
        if (far_y < 28)
            far_y = 28;

        polys[i].x[0] = cx - near_half;
        polys[i].y[0] = near_y;
        polys[i].x[1] = cx + near_half;
        polys[i].y[1] = near_y;
        polys[i].x[2] = cx + far_half;
        polys[i].y[2] = far_y;
        polys[i].x[3] = cx - far_half;
        polys[i].y[3] = far_y;
        polys[i].pattern = patterns[i & 3];
    }
}

static void draw_scene(Bitmap * bm, ClipRect * clip, unsigned int count)
{
    unsigned int i;

    bm_fill(bm, 0x00);

    for (i = 0; i < count; ++i)
        bm_polygon_fill(bm, clip, polys[i].x, polys[i].y, 4, polys[i].pattern);
}

static unsigned long measure_scene(Bitmap * bm, ClipRect * clip,
                                   unsigned int count, char turbo)
{
    unsigned long elapsed;

    TURBO_REG = turbo ? 15 : 0;
    start_cia_timer();
    draw_scene(bm, clip, count);
    elapsed = stop_cia_timer();
    TURBO_REG = 0;

    return elapsed;
}

static unsigned int ticks_to_frames(unsigned long ticks)
{
    unsigned long frames = (ticks + (PAL_FRAME_TICKS / 2)) / PAL_FRAME_TICKS;

    if (frames > 65535UL)
        return 65535;

    return (unsigned int)frames;
}

static void print_results(void)
{
    char i;

    vic_setmode(VICM_TEXT, TEXT_SCREEN_BASE, (char *)0x1000);
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;
    clrscr();

    textcolor(COLOR_WHITE);
    print_at(7, 1, "C64 GOLF POLYGON BUDGET");

    textcolor(COLOR_LT_GREY);
    print_at(3, 3, "STANDARD HIRES / OSCAR64 FILL");
    print_at(2, 5, "POLYS   1MHZ FR   TURBO FR");

    for (i = 0; i < NUM_TESTS; ++i)
    {
        char y = 7 + i * 2;

        textcolor(COLOR_CYAN);
        print_at(3, y, uint_to_str(test_counts[i]));
        textcolor(COLOR_YELLOW);
        print_at(11, y, uint_to_str(normal_frames[i]));
        textcolor(COLOR_LT_GREEN);
        print_at(22, y, uint_to_str(turbo_frames[i]));
    }

    textcolor(COLOR_LT_GREY);
    print_at(2, 17, "LOWER FRAMES = FASTER REDRAW");
    print_at(2, 19, "VICE MAY NOT EMULATE U64 TURBO.");
    print_at(2, 21, "TEST ON C64U WITH TURBO REGISTERS.");
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    char i;

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    init_polys();

    for (i = 0; i < NUM_TESTS; ++i)
    {
        normal_ticks[i] = measure_scene(&bm, &clip, test_counts[i], 0);
        normal_frames[i] = ticks_to_frames(normal_ticks[i]);
    }

    for (i = 0; i < NUM_TESTS; ++i)
    {
        turbo_ticks[i] = measure_scene(&bm, &clip, test_counts[i], 1);
        turbo_frames[i] = ticks_to_frames(turbo_ticks[i]);
    }

    TURBO_REG = 0;
    print_results();

    while (1)
        ;

    return 0;
}
