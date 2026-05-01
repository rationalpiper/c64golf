/*
 * bitmap_probe.c - simple Oscar64 hires bitmap drawing test
 *
 * This deliberately avoids 3D math. It proves whether VIC bank 1 plus
 * Oscar64 bitmap polygon fill can draw stable 2D shapes on hardware.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x4000)

static const char pat_solid[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

static const char pat_dither[8] = {
    0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55
};

static const char pat_stripe[8] = {
    0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00
};

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;

    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = color;
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    int x[6];
    int y[6];

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    bm_put_string(&bm, &clip, 56, 8, "C64 GOLF - BITMAP PROBE", BLTOP_SET);

    x[0] = 16;  y[0] = 172;
    x[1] = 304; y[1] = 172;
    x[2] = 250; y[2] = 92;
    x[3] = 70;  y[3] = 92;
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_dither);

    x[0] = 105; y[0] = 160;
    x[1] = 215; y[1] = 160;
    x[2] = 190; y[2] = 75;
    x[3] = 130; y[3] = 75;
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_solid);

    x[0] = 40;  y[0] = 135;
    x[1] = 95;  y[1] = 125;
    x[2] = 88;  y[2] = 105;
    x[3] = 48;  y[3] = 100;
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_stripe);

    x[0] = 222; y[0] = 128;
    x[1] = 274; y[1] = 118;
    x[2] = 262; y[2] = 98;
    x[3] = 226; y[3] = 96;
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_stripe);

    x[0] = 142; y[0] = 70;
    x[1] = 176; y[1] = 70;
    x[2] = 191; y[2] = 86;
    x[3] = 178; y[3] = 105;
    x[4] = 141; y[4] = 105;
    x[5] = 126; y[5] = 86;
    bm_polygon_fill(&bm, &clip, x, y, 6, pat_solid);

    bm_put_string(&bm, &clip, 88, 184, "IF YOU SEE 5 SHAPES, PASS", BLTOP_SET);

    while (1) {
    }

    return 0;
}

