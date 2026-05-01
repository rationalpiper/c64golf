/*
 * projection_probe.c - isolated Oscar64 vector3d projection test
 *
 * This deliberately avoids filled polygons and painter sorting. It proves
 * whether mat4_make_perspective() plus vec3_project() can turn known 3D
 * view-space points into stable 2D bitmap coordinates on real C64U hardware.
 *
 * Expected output:
 *   - title text at top
 *   - a centered crosshair
 *   - a large near rectangle connected to a smaller far rectangle
 *   - several projected point crosses
 *
 * If the old polygon test failed only because of fill/sort complexity, this
 * should draw a clean wireframe perspective box.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <gfx/vector3d.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x4000)

#define NUM_POINTS 12

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;

    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = color;
}

static void draw_cross(const Bitmap * bm, const ClipRect * clip, int x, int y)
{
    bm_line(bm, clip, x - 3, y, x + 3, y, 0xff, LINOP_SET);
    bm_line(bm, clip, x, y - 3, x, y + 3, 0xff, LINOP_SET);
}

static void draw_projected_line(const Bitmap * bm, const ClipRect * clip,
                                const int * sx, const int * sy,
                                char a, char b)
{
    bm_line(bm, clip, sx[a], sy[a], sx[b], sy[b], 0xff, LINOP_SET);
}

static int clamp_screen_x(float x)
{
    int sx = (int)((x + 1.0) * 160.0);

    if (sx < 0)
        sx = 0;
    else if (sx > 319)
        sx = 319;

    return sx;
}

static int clamp_screen_y(float y)
{
    int sy = (int)((1.0 - y) * 100.0);

    if (sy < 0)
        sy = 0;
    else if (sy > 199)
        sy = 199;

    return sy;
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj;
    Vector3 points[NUM_POINTS];
    int sx[NUM_POINTS];
    int sy[NUM_POINTS];
    char i;

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_GREEN;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    bm_put_string(&bm, &clip, 52, 8, "C64 GOLF - 3D PROJECTION", BLTOP_SET);
    bm_put_string(&bm, &clip, 62, 184, "PERSPECTIVE BOX = PASS", BLTOP_SET);

    /* Crosshair and horizon/center references are pure 2D. */
    bm_line(&bm, &clip, 0, 100, 319, 100, 0x88, LINOP_SET);
    bm_line(&bm, &clip, 160, 24, 160, 176, 0x88, LINOP_SET);
    draw_cross(&bm, &clip, 160, 100);

    /*
     * Points are already in camera/view space: +Z is forward. This keeps the
     * probe away from look-at matrix questions and tests projection alone.
     */
    vec3_set(&points[0], -3.0, -2.0,  8.0); /* near rectangle */
    vec3_set(&points[1],  3.0, -2.0,  8.0);
    vec3_set(&points[2],  3.0,  2.0,  8.0);
    vec3_set(&points[3], -3.0,  2.0,  8.0);

    vec3_set(&points[4], -3.0, -2.0, 18.0); /* far rectangle */
    vec3_set(&points[5],  3.0, -2.0, 18.0);
    vec3_set(&points[6],  3.0,  2.0, 18.0);
    vec3_set(&points[7], -3.0,  2.0, 18.0);

    vec3_set(&points[8],   0.0,  0.0,  6.0); /* center depth points */
    vec3_set(&points[9],   0.0,  0.0, 12.0);
    vec3_set(&points[10],  0.0,  0.0, 24.0);
    vec3_set(&points[11],  0.0,  3.0, 12.0);

    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    for (i = 0; i < NUM_POINTS; ++i)
    {
        Vector3 projected;

        vec3_project(&projected, &proj, &points[i]);
        sx[i] = clamp_screen_x(projected.v[0]);
        sy[i] = clamp_screen_y(projected.v[1]);
        draw_cross(&bm, &clip, sx[i], sy[i]);
    }

    /* Near rectangle. */
    draw_projected_line(&bm, &clip, sx, sy, 0, 1);
    draw_projected_line(&bm, &clip, sx, sy, 1, 2);
    draw_projected_line(&bm, &clip, sx, sy, 2, 3);
    draw_projected_line(&bm, &clip, sx, sy, 3, 0);

    /* Far rectangle. */
    draw_projected_line(&bm, &clip, sx, sy, 4, 5);
    draw_projected_line(&bm, &clip, sx, sy, 5, 6);
    draw_projected_line(&bm, &clip, sx, sy, 6, 7);
    draw_projected_line(&bm, &clip, sx, sy, 7, 4);

    /* Depth connectors. */
    draw_projected_line(&bm, &clip, sx, sy, 0, 4);
    draw_projected_line(&bm, &clip, sx, sy, 1, 5);
    draw_projected_line(&bm, &clip, sx, sy, 2, 6);
    draw_projected_line(&bm, &clip, sx, sy, 3, 7);

    while (1) {
    }

    return 0;
}
