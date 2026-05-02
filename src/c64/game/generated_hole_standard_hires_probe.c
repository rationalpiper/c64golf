/*
 * generated_hole_standard_hires_probe.c
 *
 * Standard-hires hardware probe built from one high-detail draw-list export
 * of src/tools/course_model_editor/ dogleg-left-water with lateral terrain
 * curvature enabled.
 * The source export was generated in signed 12.4 yard coordinates, then
 * projected into a compact screen-error-decimated standard-hires draw list so
 * the PRG can preserve the validated $4000 screen / $6000 bitmap memory layout
 * without drawing subpixel far mesh clutter.
 * Strict phase constraints: no AFLI, no REU, no split-screen, no tree stamps,
 * and no golfer animation.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0880, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <conio.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x4000)
#define TEXT_SCREEN_BASE ((char *)0x0400)
#define TURBO_REG (*(volatile unsigned char *)0xd031)
#define CIA1_PRA (*(volatile unsigned char *)0xdc00)
#define CIA1_PRB (*(volatile unsigned char *)0xdc01)
#define CIA1_DDRA (*(volatile unsigned char *)0xdc02)
#define CIA1_DDRB (*(volatile unsigned char *)0xdc03)

#define NUM_LEVELS 3
#define NUM_TERRAINS 14
#define NTSC_CIA_TICKS_PER_SEC 1022727UL
#define NTSC_FRAME_TICKS 17045UL
#define PAL_FRAME_TICKS 19656UL
#define CAMERA_HORIZON 72
#ifndef DEBUG_WIREFRAME
#define DEBUG_WIREFRAME 1
#endif

static const unsigned int detail_counts[NUM_LEVELS] = { 92, 137, 183 };

#define POLY_COUNT 183

static const unsigned char poly_terrain[183] = {
    0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2,
};

static const unsigned char poly_xlo[732] = {
    0, 63, 196, 124, 172, 159, 167, 169, 163, 142, 159, 172, 150, 124, 142, 163, 148, 114, 124, 150, 149, 143, 143, 148,
    143, 136, 137, 143, 136, 130, 131, 137, 130, 123, 125, 131, 123, 116, 120, 125, 116, 109, 114, 120, 145, 203, 149, 95,
    151, 145, 143, 149, 145, 138, 136, 143, 138, 131, 130, 136, 131, 124, 123, 130, 124, 117, 116, 123, 154, 147, 145, 151,
    117, 109, 109, 116, 147, 140, 138, 145, 140, 132, 131, 138, 132, 125, 124, 131, 125, 117, 117, 124, 157, 150, 147, 154,
    117, 109, 109, 117, 150, 142, 140, 147, 142, 134, 132, 140, 134, 125, 125, 132, 159, 151, 150, 157, 125, 117, 117, 125,
    151, 143, 142, 150, 117, 108, 109, 117, 161, 153, 151, 159, 135, 126, 125, 134, 153, 144, 143, 151, 126, 117, 117, 125,
    163, 154, 153, 161, 117, 108, 108, 117, 135, 126, 126, 135, 154, 145, 144, 153, 126, 117, 117, 126, 145, 136, 135, 144,
    165, 156, 154, 163, 117, 108, 108, 117, 136, 127, 126, 135, 156, 147, 145, 154, 127, 117, 117, 126, 147, 137, 136, 145,
    167, 158, 156, 165, 117, 107, 108, 117, 137, 128, 127, 136, 158, 148, 147, 156, 128, 117, 117, 127, 148, 139, 137, 147,
    169, 160, 158, 167, 117, 107, 107, 117, 139, 128, 128, 137, 160, 150, 148, 158, 128, 118, 117, 128, 150, 140, 139, 148,
    172, 162, 160, 169, 118, 107, 107, 117, 140, 129, 128, 139, 162, 152, 150, 160, 129, 118, 118, 128, 152, 141, 140, 150,
    175, 164, 162, 172, 118, 106, 107, 118, 141, 130, 129, 140, 164, 153, 152, 162, 130, 118, 118, 129, 153, 142, 141, 152,
    178, 167, 164, 175, 118, 106, 106, 118, 142, 131, 130, 141, 167, 156, 153, 164, 131, 118, 118, 130, 156, 144, 142, 153,
    181, 170, 167, 178, 118, 105, 106, 118, 144, 131, 131, 142, 170, 158, 156, 167, 131, 118, 118, 131, 158, 145, 144, 156,
    186, 173, 170, 181, 118, 105, 105, 118, 145, 132, 131, 144, 173, 160, 158, 170, 132, 119, 118, 131, 160, 147, 145, 158,
    119, 104, 105, 118, 147, 133, 132, 145, 190, 176, 173, 186, 176, 162, 160, 173, 133, 119, 119, 132, 162, 148, 147, 160,
    119, 104, 104, 119, 148, 133, 133, 147, 133, 118, 119, 133, 193, 178, 176, 190, 178, 163, 162, 176, 118, 103, 104, 119,
    163, 148, 148, 162, 148, 133, 133, 148, 133, 117, 118, 133, 117, 101, 103, 118, 196, 180, 178, 193, 180, 164, 163, 178,
    164, 148, 148, 163, 148, 132, 133, 148, 132, 115, 117, 133, 115, 99, 101, 117, 198, 182, 180, 196, 182, 165, 164, 180,
    165, 148, 148, 164, 148, 131, 132, 148, 131, 114, 115, 132, 114, 96, 99, 115, 201, 184, 182, 198, 184, 166, 165, 182,
    166, 148, 148, 165, 148, 130, 131, 148, 130, 112, 114, 131, 112, 93, 96, 114, 205, 186, 184, 201, 186, 168, 166, 184,
    168, 149, 148, 166, 149, 129, 130, 148, 129, 109, 112, 130, 109, 89, 93, 112, 209, 189, 186, 205, 189, 169, 168, 186,
    169, 149, 149, 168, 149, 128, 129, 149, 128, 106, 109, 129, 106, 84, 89, 109, 214, 193, 189, 209, 193, 171, 169, 189,
    171, 149, 149, 169, 149, 126, 128, 149, 126, 103, 106, 128, 103, 79, 84, 106, 220, 197, 193, 214, 197, 173, 171, 193,
    173, 149, 149, 171, 149, 124, 126, 149, 124, 99, 103, 126, 99, 73, 79, 103, 227, 202, 197, 220, 202, 176, 173, 197,
    176, 149, 149, 173, 149, 122, 124, 149, 122, 95, 99, 124, 95, 66, 73, 99, 235, 207, 202, 227, 207, 179, 176, 202,
    179, 150, 149, 176, 150, 120, 122, 149, 120, 89, 95, 122, 89, 57, 66, 95, 245, 214, 207, 235, 214, 183, 179, 207,
    183, 150, 150, 179, 150, 117, 120, 150, 117, 81, 89, 120, 81, 46, 57, 89, 2, 224, 214, 245, 224, 187, 183, 214,
    187, 151, 150, 183, 151, 113, 117, 150, 113, 73, 81, 117, 73, 31, 46, 81, 19, 235, 224, 2, 235, 194, 187, 224,
    194, 151, 151, 187, 151, 107, 113, 151, 107, 60, 73, 113, 60, 12, 31, 73, 43, 252, 235, 19, 252, 203, 194, 235,
    203, 152, 151, 194, 152, 99, 107, 151, 99, 43, 60, 107,
};

static const unsigned char poly_xhi[183] = {
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 9, 0,
    0, 0, 0,
};

static const unsigned char poly_y[732] = {
    199, 199, 77, 77, 79, 78, 77, 77, 81, 80, 78, 79, 82, 83, 80, 81, 86, 87, 83, 82, 87, 86, 85, 86,
    86, 86, 84, 85, 86, 86, 84, 84, 86, 86, 84, 84, 86, 88, 85, 84, 88, 90, 87, 85, 98, 95, 92, 94,
    89, 88, 86, 87, 88, 87, 86, 86, 87, 87, 86, 86, 87, 88, 86, 86, 88, 89, 88, 86, 90, 89, 88, 89,
    89, 91, 90, 88, 89, 88, 87, 88, 88, 89, 87, 87, 89, 89, 88, 87, 89, 90, 89, 88, 92, 91, 89, 90,
    90, 92, 91, 89, 91, 90, 88, 89, 90, 90, 89, 88, 90, 91, 89, 89, 93, 91, 91, 92, 91, 92, 90, 89,
    91, 91, 90, 91, 92, 94, 92, 90, 94, 93, 91, 93, 91, 92, 91, 90, 93, 92, 91, 91, 92, 93, 92, 91,
    95, 94, 93, 94, 93, 95, 94, 92, 92, 93, 92, 91, 94, 93, 92, 93, 93, 94, 93, 92, 93, 93, 92, 92,
    96, 95, 94, 95, 94, 96, 95, 93, 93, 94, 93, 92, 95, 94, 93, 94, 94, 95, 94, 93, 94, 94, 93, 93,
    97, 96, 95, 96, 95, 97, 96, 94, 94, 95, 94, 93, 96, 95, 94, 95, 95, 96, 95, 94, 95, 95, 94, 94,
    98, 97, 96, 97, 96, 98, 97, 95, 95, 96, 95, 94, 97, 97, 95, 96, 96, 97, 96, 95, 97, 97, 95, 95,
    100, 98, 97, 98, 97, 99, 98, 96, 97, 97, 96, 95, 98, 98, 97, 97, 97, 98, 97, 96, 98, 98, 97, 97,
    101, 100, 98, 100, 98, 100, 99, 97, 98, 99, 97, 97, 100, 99, 98, 98, 99, 100, 98, 97, 99, 99, 98, 98,
    103, 102, 100, 101, 100, 102, 100, 98, 99, 100, 99, 98, 102, 101, 99, 100, 100, 101, 100, 99, 101, 101, 99, 99,
    105, 103, 102, 103, 101, 103, 102, 100, 101, 102, 100, 99, 103, 103, 101, 102, 102, 103, 101, 100, 103, 103, 101, 101,
    107, 106, 103, 105, 103, 105, 103, 101, 103, 104, 102, 101, 106, 105, 103, 103, 104, 105, 103, 102, 105, 105, 103, 103,
    105, 107, 105, 103, 105, 105, 104, 103, 110, 108, 106, 107, 108, 107, 105, 106, 105, 107, 105, 104, 107, 107, 105, 105,
    107, 109, 107, 105, 107, 107, 105, 105, 107, 108, 107, 105, 113, 111, 108, 110, 111, 110, 107, 108, 108, 110, 109, 107,
    110, 109, 107, 107, 109, 109, 107, 107, 109, 110, 108, 107, 110, 112, 110, 108, 115, 113, 111, 113, 113, 112, 110, 111,
    112, 112, 109, 110, 112, 112, 109, 109, 112, 113, 110, 109, 113, 114, 112, 110, 118, 116, 113, 115, 116, 115, 112, 113,
    115, 114, 112, 112, 114, 115, 112, 112, 115, 116, 113, 112, 116, 118, 114, 113, 121, 119, 116, 118, 119, 118, 115, 116,
    118, 117, 114, 115, 117, 118, 115, 114, 118, 119, 116, 115, 119, 121, 118, 116, 125, 123, 119, 121, 123, 122, 118, 119,
    122, 121, 117, 118, 121, 122, 118, 117, 122, 123, 119, 118, 123, 125, 121, 119, 129, 127, 123, 125, 127, 126, 122, 123,
    126, 125, 121, 122, 125, 126, 122, 121, 126, 127, 123, 122, 127, 129, 125, 123, 134, 132, 127, 129, 132, 131, 126, 127,
    131, 130, 125, 126, 130, 131, 126, 125, 131, 132, 127, 126, 132, 135, 129, 127, 140, 138, 132, 134, 138, 136, 131, 132,
    136, 136, 130, 131, 136, 137, 131, 130, 137, 138, 132, 131, 138, 141, 135, 132, 147, 145, 138, 140, 145, 143, 136, 138,
    143, 143, 136, 136, 143, 144, 137, 136, 144, 146, 138, 137, 146, 149, 141, 138, 155, 153, 145, 147, 153, 152, 143, 145,
    152, 151, 143, 143, 151, 152, 144, 143, 152, 155, 146, 144, 155, 158, 149, 146, 166, 163, 153, 155, 163, 162, 152, 153,
    162, 162, 151, 152, 162, 163, 152, 151, 163, 166, 155, 152, 166, 170, 158, 155, 179, 176, 163, 166, 176, 175, 162, 163,
    175, 175, 162, 162, 175, 177, 163, 162, 177, 180, 166, 163, 180, 185, 170, 166, 196, 193, 176, 179, 193, 193, 175, 176,
    193, 193, 175, 175, 193, 195, 177, 175, 195, 199, 180, 177, 199, 199, 185, 180, 199, 199, 193, 196, 199, 199, 193, 193,
    199, 199, 193, 193, 199, 199, 195, 193, 199, 199, 199, 195,
};

/* Export summary: 183 quad records, 190 screen-error draw polys, 7 collapsed skipped, source hole Dogleg Left Carry, lateral curvature pass. */

static const char pat_solid[8] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
static const char pat_dither[8] = { 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55 };
static const char pat_light_dither[8] = { 0x88, 0x22, 0x88, 0x22, 0x88, 0x22, 0x88, 0x22 };
static const char pat_dark_dither[8] = { 0x11, 0x44, 0x11, 0x44, 0x11, 0x44, 0x11, 0x44 };
static const char pat_stripe_h[8] = { 0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00 };
static const char pat_stripe_v[8] = { 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99 };
static const char pat_dots[8] = { 0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00 };
static const char pat_clear[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

static const char * terrain_patterns[NUM_TERRAINS] = {
    pat_solid, pat_solid, pat_solid, pat_solid, pat_solid, pat_solid,
    pat_solid, pat_solid, pat_solid, pat_solid, pat_solid, pat_solid,
    pat_solid, pat_solid
};

static const unsigned char terrain_colors[NUM_TERRAINS] = {
    (VCOL_GREEN << 4) | VCOL_DARK_GREY,  /* base */
    (VCOL_GREEN << 4) | VCOL_DARK_GREY,  /* rough */
    (VCOL_GREEN << 4) | VCOL_GREEN,      /* fairway: intentionally flat */
    (VCOL_LT_GREEN << 4) | VCOL_LT_GREEN,/* green: intentionally flat */
    (VCOL_LT_BLUE << 4) | VCOL_BLUE,     /* water */
    (VCOL_YELLOW << 4) | VCOL_BROWN,     /* bunker */
    (VCOL_BLUE << 4) | VCOL_BLUE,        /* water bank shadow */
    (VCOL_LT_BLUE << 4) | VCOL_LT_BLUE,  /* water highlight */
    (VCOL_BROWN << 4) | VCOL_BROWN,      /* bunker lip */
    (VCOL_YELLOW << 4) | VCOL_YELLOW,    /* bunker shadow/detail */
    (VCOL_DARK_GREY << 4) | VCOL_GREEN,  /* fairway low-side contour */
    (VCOL_LT_GREEN << 4) | VCOL_LT_GREEN,/* fairway high-side contour */
    (VCOL_GREEN << 4) | VCOL_GREEN,      /* green low-side contour */
    (VCOL_LT_GREEN << 4) | VCOL_LT_GREEN /* green high-side contour */
};

static unsigned long normal_ticks[NUM_LEVELS];
static unsigned long turbo_ticks[NUM_LEVELS];
static unsigned int normal_ms[NUM_LEVELS];
static unsigned int turbo_ms[NUM_LEVELS];
static unsigned int normal_pal_frames[NUM_LEVELS];
static unsigned int turbo_pal_frames[NUM_LEVELS];
static unsigned int normal_ntsc_frames[NUM_LEVELS];
static unsigned int turbo_ntsc_frames[NUM_LEVELS];

static char * uint_to_str(unsigned int val)
{
    static char buf[6];
    char i = 5;
    buf[5] = 0;
    if (val == 0) { buf[4] = '0'; return &buf[4]; }
    while (val > 0 && i > 0) { --i; buf[i] = '0' + (char)(val % 10); val /= 10; }
    return &buf[i];
}

static char * ulong_to_str(unsigned long val)
{
    static char buf[11];
    char i = 10;
    buf[10] = 0;
    if (val == 0) { buf[9] = '0'; return &buf[9]; }
    while (val > 0 && i > 0) { --i; buf[i] = '0' + (char)(val % 10); val /= 10; }
    return &buf[i];
}

static void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s) putch(*s++);
}

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;
    for (i = 0; i < 1000; ++i) SCREEN_BASE[i] = color;
}

static void set_cell_colors_for_bbox(int minx, int maxx, int miny, int maxy, unsigned char terrain)
{
    int cx0, cx1, cy0, cy1;
    int cy, cx;
    unsigned char color;

    if (minx < 0) minx = 0;
    if (maxx > 319) maxx = 319;
    if (miny < 0) miny = 0;
    if (maxy > 199) maxy = 199;
    if (terrain >= NUM_TERRAINS) terrain = 0;
    cx0 = minx >> 3;
    cx1 = maxx >> 3;
    cy0 = miny >> 3;
    cy1 = maxy >> 3;
    color = terrain_colors[terrain];
    for (cy = cy0; cy <= cy1; ++cy)
        for (cx = cx0; cx <= cx1; ++cx)
            SCREEN_BASE[cy * 40 + cx] = color;
}

static void draw_quad(Bitmap * bm, ClipRect * clip, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, const char * pattern)
{
    int x[4], y[4];
    x[0] = x0; y[0] = y0; x[1] = x1; y[1] = y1; x[2] = x2; y[2] = y2; x[3] = x3; y[3] = y3;
    bm_polygon_fill(bm, clip, x, y, 4, pattern);
}

#if DEBUG_WIREFRAME
static void outline_quad(Bitmap * bm, ClipRect * clip, int * x, int * y)
{
    bm_line(bm, clip, x[0], y[0], x[1], y[1], 0xff, LINOP_SET);
    bm_line(bm, clip, x[1], y[1], x[2], y[2], 0xff, LINOP_SET);
    bm_line(bm, clip, x[2], y[2], x[3], y[3], 0xff, LINOP_SET);
    bm_line(bm, clip, x[3], y[3], x[0], y[0], 0xff, LINOP_SET);
}
#endif

static void draw_background(Bitmap * bm, ClipRect * clip)
{
    draw_quad(bm, clip, 0, 0, 319, 0, 319, CAMERA_HORIZON, 0, CAMERA_HORIZON, pat_clear);
    draw_quad(bm, clip, 0, CAMERA_HORIZON, 319, CAMERA_HORIZON, 319, 199, 0, 199, pat_solid);
    bm_line(bm, clip, 0, CAMERA_HORIZON, 319, CAMERA_HORIZON, 0xff, LINOP_SET);
}

static unsigned char point_in_quad(int px, int py, int * x, int * y)
{
    unsigned char inside = 0;
    char i, j;
    for (i = 0, j = 3; i < 4; j = i++)
    {
        if (((y[i] > py) != (y[j] > py)) &&
            (px < (long)(x[j] - x[i]) * (long)(py - y[i]) / (long)(y[j] - y[i]) + x[i]))
            inside = !inside;
    }
    return inside;
}

static unsigned char hash_pixel(unsigned int x, unsigned int y, unsigned int seed)
{
    unsigned int h = seed;
    h ^= x * 73u;
    h ^= y * 151u;
    h ^= h >> 7;
    h *= 109u;
    h ^= h >> 9;
    return (unsigned char)h;
}

static void scatter_dark_pixels(Bitmap * bm, int * x, int * y, int minx, int maxx, int miny, int maxy, unsigned char terrain, unsigned int seed)
{
    int px, py;
    unsigned char threshold = 0;

    if (terrain == 0) threshold = 18;      /* base: light random texture */
    else if (terrain == 1) threshold = 34; /* rough: stronger random texture */
    else if (terrain == 2) return;         /* fairway stays flat during shape work */
    else return;

    if (minx < 0) minx = 0;
    if (maxx > 319) maxx = 319;
    if (miny < CAMERA_HORIZON) miny = CAMERA_HORIZON;
    if (maxy > 199) maxy = 199;

    for (py = miny; py <= maxy; py += 1)
    {
        unsigned char row_threshold = threshold;
        if (terrain == 2 && (py - miny < 2 || maxy - py < 2)) row_threshold = 42;
        for (px = minx; px <= maxx; px += 2)
        {
            if (hash_pixel((unsigned int)(px >> 1), (unsigned int)py, seed) < row_threshold &&
                point_in_quad(px, py, x, y))
                bm_put(bm, px, py, false);
        }
    }
}

static char draw_poly_record(Bitmap * bm, ClipRect * clip, unsigned int i)
{
    int x[4], y[4];
    int minx, maxx, miny, maxy;
    unsigned int p;
    unsigned char bits;

    p = i << 2;
    bits = poly_xhi[i];
    x[0] = poly_xlo[p] + ((bits & 1) ? 256 : 0); y[0] = poly_y[p];
    x[1] = poly_xlo[p + 1] + ((bits & 2) ? 256 : 0); y[1] = poly_y[p + 1];
    x[2] = poly_xlo[p + 2] + ((bits & 4) ? 256 : 0); y[2] = poly_y[p + 2];
    x[3] = poly_xlo[p + 3] + ((bits & 8) ? 256 : 0); y[3] = poly_y[p + 3];

    minx = x[0]; maxx = x[0]; miny = y[0]; maxy = y[0];
    if (x[1] < minx) minx = x[1]; if (x[1] > maxx) maxx = x[1];
    if (x[2] < minx) minx = x[2]; if (x[2] > maxx) maxx = x[2];
    if (x[3] < minx) minx = x[3]; if (x[3] > maxx) maxx = x[3];
    if (y[1] < miny) miny = y[1]; if (y[1] > maxy) maxy = y[1];
    if (y[2] < miny) miny = y[2]; if (y[2] > maxy) maxy = y[2];
    if (y[3] < miny) miny = y[3]; if (y[3] > maxy) maxy = y[3];

    if (minx == maxx || miny == maxy) return 0;
    if (maxx < clip->left || minx >= clip->right) return 0;
    if (maxy < clip->top || miny >= clip->bottom) return 0;
#if DEBUG_WIREFRAME
    if (poly_terrain[i] == 2 && (maxy - miny) < 2) return 0;
#endif

#if DEBUG_WIREFRAME
    outline_quad(bm, clip, x, y);
#else
    set_cell_colors_for_bbox(minx, maxx, miny, maxy, poly_terrain[i]);
    bm_polygon_fill(bm, clip, x, y, 4, terrain_patterns[poly_terrain[i]]);
#endif
    return 1;
}

static void draw_scene(Bitmap * bm, ClipRect * clip, unsigned int count)
{
    unsigned int i = 0;
    unsigned int drawn = 0;

    bm_fill(bm, 0x00);
#if DEBUG_WIREFRAME
    set_hires_colors(VCOL_WHITE, VCOL_GREEN);
    bm_line(bm, clip, 0, CAMERA_HORIZON, 319, CAMERA_HORIZON, 0xff, LINOP_SET);
#else
    draw_background(bm, clip);
#endif

    while (drawn < count && i < POLY_COUNT)
    {
        if (draw_poly_record(bm, clip, i))
        {
            ++drawn;
        }
        ++i;
    }
}

static void start_cia_timer(void)
{
    *(volatile unsigned char *)0xdc0e = 0x00;
    *(volatile unsigned char *)0xdc0f = 0x00;
    *(volatile unsigned char *)0xdc04 = 0xff;
    *(volatile unsigned char *)0xdc05 = 0xff;
    *(volatile unsigned char *)0xdc06 = 0xff;
    *(volatile unsigned char *)0xdc07 = 0xff;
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

static unsigned int ticks_to_ms(unsigned long ticks)
{
    unsigned long ms = (ticks * 1000UL + NTSC_CIA_TICKS_PER_SEC / 2UL) / NTSC_CIA_TICKS_PER_SEC;
    if (ms > 65535UL) return 65535;
    return (unsigned int)ms;
}

static unsigned int ticks_to_frames(unsigned long ticks, unsigned long frame_ticks)
{
    unsigned long frames = (ticks + frame_ticks / 2UL) / frame_ticks;
    if (frames > 65535UL) return 65535;
    return (unsigned int)frames;
}

static unsigned long measure_scene(Bitmap * bm, ClipRect * clip, unsigned int count, char turbo)
{
    unsigned long elapsed;
    TURBO_REG = turbo ? 15 : 0;
    start_cia_timer();
    draw_scene(bm, clip, count);
    elapsed = stop_cia_timer();
    TURBO_REG = 0;
    return elapsed;
}

static void print_result_block(char row, char mode, unsigned int polys, unsigned long ticks, unsigned int ms, unsigned int pal, unsigned int ntsc)
{
    unsigned int sec = ms / 1000;

    textcolor(mode == 'T' ? COLOR_LT_GREEN : COLOR_YELLOW);
    gotoxy(0, row); putch(mode);
    print_at(2, row, uint_to_str(polys));
    print_at(7, row, ulong_to_str(ticks));
    textcolor(COLOR_CYAN);
    print_at(0, row + 1, "MS"); print_at(2, row + 1, uint_to_str(ms));
    print_at(8, row + 1, "S"); print_at(10, row + 1, uint_to_str(sec));
    print_at(14, row + 1, "PAL"); print_at(18, row + 1, uint_to_str(pal));
    print_at(25, row + 1, "NTSC"); print_at(30, row + 1, uint_to_str(ntsc));
}

static void print_results(void)
{
    char i;
    vic_setmode(VICM_TEXT, TEXT_SCREEN_BASE, (char *)0x1000);
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(2, 0, "GENERATED HOLE HIRES PROBE");
    textcolor(COLOR_LT_GREY);
    print_at(0, 2, "DOGLEG CURVED COURSE POLYGONS");
    print_at(0, 4, "M POLYS TICKS");
    for (i = 0; i < NUM_LEVELS; ++i)
        print_result_block(6 + i * 6, 'N', detail_counts[i], normal_ticks[i], normal_ms[i], normal_pal_frames[i], normal_ntsc_frames[i]);
    print_at(0, 23, "ANY KEY: TURBO TABLE");
}

static void print_turbo_results(void)
{
    char i;
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(4, 0, "TURBO RENDER TIMING");
    textcolor(COLOR_LT_GREY);
    print_at(0, 2, "C64U MENU: U64 TURBO REGISTERS");
    print_at(0, 4, "M POLYS TICKS");
    for (i = 0; i < NUM_LEVELS; ++i)
        print_result_block(6 + i * 6, 'T', detail_counts[i], turbo_ticks[i], turbo_ms[i], turbo_pal_frames[i], turbo_ntsc_frames[i]);
    textcolor(COLOR_LT_GREY);
    print_at(0, 23, "ANY KEY: VISUAL, THEN CYCLE");
}

static void show_text_screen(void)
{
    TURBO_REG = 0;
    vic_setmode(VICM_TEXT, TEXT_SCREEN_BASE, (char *)0x1000);
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;
}

static void show_hires_screen(void)
{
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_GREEN;
    vic.color_back = VCOL_BLACK;
    set_hires_colors(VCOL_LT_GREEN, VCOL_BLACK);
}

static void print_live_header(void)
{
    show_text_screen();
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(3, 0, "LIVE TIMING BUILD 5");
    print_at(1, 1, "GENERATED HOLE TIMING LIVE");
    textcolor(COLOR_LT_GREY);
    print_at(0, 3, "MODE POLY TICKS  MS   S  PAL NTSC");
    print_at(0, 21, "ROWS APPEAR AFTER EACH RENDER");
    print_at(0, 22, "AFTER T300: ANY KEY FOR VISUAL");
}

static void print_start_screen(void)
{
    show_text_screen();
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(3, 1, "LIVE TIMING BUILD 5");
    textcolor(COLOR_CYAN);
    print_at(5, 4, "GENTIME2 / TIMING2");
    textcolor(COLOR_LT_GREY);
    print_at(0, 7, "STANDARD HIRES ONLY");
    print_at(0, 9, "NO AFLI REU SPLIT TREES GOLFER");
    print_at(0, 12, "THIS SCREEN APPEARS BEFORE");
    print_at(0, 13, "ANY BENCHMARK OR HIRES RENDER");
    print_at(0, 18, "PRESS ANY KEY TO START TIMING");
}

static void print_live_progress(char row, char mode, unsigned int polys)
{
    textcolor(mode == 'T' ? COLOR_LT_GREEN : COLOR_YELLOW);
    gotoxy(0, row); putch(mode);
    print_at(2, row, uint_to_str(polys));
    textcolor(COLOR_LT_GREY);
    print_at(7, row, "MEASURING...");
}

static void print_live_result(char row, char mode, unsigned int polys, unsigned long ticks, unsigned int ms, unsigned int pal, unsigned int ntsc)
{
    unsigned int sec = ms / 1000;

    textcolor(mode == 'T' ? COLOR_LT_GREEN : COLOR_YELLOW);
    gotoxy(0, row); putch(mode);
    print_at(2, row, uint_to_str(polys));
    textcolor(COLOR_WHITE);
    print_at(7, row, "            ");
    print_at(7, row, ulong_to_str(ticks));
    textcolor(COLOR_CYAN);
    print_at(16, row, "     ");
    print_at(16, row, uint_to_str(ms));
    print_at(22, row, "   ");
    print_at(22, row, uint_to_str(sec));
    print_at(26, row, "    ");
    print_at(26, row, uint_to_str(pal));
    print_at(31, row, "     ");
    print_at(31, row, uint_to_str(ntsc));
}

static char raw_key_pressed(void)
{
    unsigned char old_ddra = CIA1_DDRA;
    unsigned char old_ddrb = CIA1_DDRB;
    unsigned char old_pra = CIA1_PRA;
    char row;
    char pressed = 0;
    CIA1_DDRA = 0xff;
    CIA1_DDRB = 0x00;
    for (row = 0; row < 8; ++row)
    {
        CIA1_PRA = (unsigned char)~(1 << row);
        if (CIA1_PRB != 0xff) { pressed = 1; break; }
    }
    CIA1_PRA = old_pra;
    CIA1_DDRA = old_ddra;
    CIA1_DDRB = old_ddrb;
    return pressed;
}

static void wait_for_key_release(void)
{
    while (raw_key_pressed()) ;
}

static void wait_for_keypress(void)
{
    wait_for_key_release();
    while (!raw_key_pressed()) ;
    wait_for_key_release();
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    char i;
    char level = 0;
    char key_was_down = 0;

    mmap_trampoline();
    bm_init(&bm, BITMAP_BASE, 40, 25);
    clip.left = 0; clip.top = 0; clip.right = 320; clip.bottom = 200;

    print_start_screen();
    wait_for_keypress();
    print_live_header();
    for (i = 0; i < NUM_LEVELS; ++i)
    {
        print_live_progress(5 + i, 'N', detail_counts[i]);
        normal_ticks[i] = measure_scene(&bm, &clip, detail_counts[i], 0);
        normal_ms[i] = ticks_to_ms(normal_ticks[i]);
        normal_pal_frames[i] = ticks_to_frames(normal_ticks[i], PAL_FRAME_TICKS);
        normal_ntsc_frames[i] = ticks_to_frames(normal_ticks[i], NTSC_FRAME_TICKS);
        show_text_screen();
        print_live_result(5 + i, 'N', detail_counts[i], normal_ticks[i], normal_ms[i], normal_pal_frames[i], normal_ntsc_frames[i]);
    }
    for (i = 0; i < NUM_LEVELS; ++i)
    {
        print_live_progress(10 + i, 'T', detail_counts[i]);
        turbo_ticks[i] = measure_scene(&bm, &clip, detail_counts[i], 1);
        turbo_ms[i] = ticks_to_ms(turbo_ticks[i]);
        turbo_pal_frames[i] = ticks_to_frames(turbo_ticks[i], PAL_FRAME_TICKS);
        turbo_ntsc_frames[i] = ticks_to_frames(turbo_ticks[i], NTSC_FRAME_TICKS);
        show_text_screen();
        print_live_result(10 + i, 'T', detail_counts[i], turbo_ticks[i], turbo_ms[i], turbo_pal_frames[i], turbo_ntsc_frames[i]);
    }

    TURBO_REG = 0;
    wait_for_keypress();

    show_hires_screen();
    TURBO_REG = 15;
    draw_scene(&bm, &clip, detail_counts[level]);
    TURBO_REG = 0;

    while (1)
    {
        char key = raw_key_pressed();
        if (key && !key_was_down)
        {
            ++level;
            if (level >= NUM_LEVELS) level = 0;
            TURBO_REG = 15;
            draw_scene(&bm, &clip, detail_counts[level]);
            TURBO_REG = 0;
            key_was_down = 1;
        }
        else if (!key)
        {
            key_was_down = 0;
        }
    }
    return 0;
}
