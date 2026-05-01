/*
 * terrain_probe.c - golf-like projected terrain fill test
 *
 * This probe keeps the known-good projection path from projection_probe.c and
 * filled_projection_probe.c, but changes the geometry to terrain-like view-space
 * trapezoids. It still avoids the old custom camera/view matrix and sorting.
 *
 * Expected output:
 *   - title text at top
 *   - broad rough/background trapezoid
 *   - narrowing fairway wedge receding toward the horizon
 *   - small green near the horizon
 *   - water/bunker side patches
 *
 * If this works, the next risk is painter sorting and then camera/view setup.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <gfx/vector3d.h>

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

static const char pat_dots[8] = {
    0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00
};

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;

    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = color;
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

static void project_point(const Matrix4 * proj, float x, float y, float z,
                          int * sx, int * sy)
{
    Vector3 p;
    Vector3 projected;

    vec3_set(&p, x, y, z);
    vec3_project(&projected, proj, &p);

    *sx = clamp_screen_x(projected.v[0]);
    *sy = clamp_screen_y(projected.v[1]);
}

static void project_quad(const Matrix4 * proj,
                         float x0, float y0, float z0,
                         float x1, float y1, float z1,
                         float x2, float y2, float z2,
                         float x3, float y3, float z3,
                         int * sx, int * sy)
{
    project_point(proj, x0, y0, z0, &sx[0], &sy[0]);
    project_point(proj, x1, y1, z1, &sx[1], &sy[1]);
    project_point(proj, x2, y2, z2, &sx[2], &sy[2]);
    project_point(proj, x3, y3, z3, &sx[3], &sy[3]);
}

static void outline_quad(const Bitmap * bm, const ClipRect * clip,
                         const int * x, const int * y)
{
    bm_line(bm, clip, x[0], y[0], x[1], y[1], 0xff, LINOP_SET);
    bm_line(bm, clip, x[1], y[1], x[2], y[2], 0xff, LINOP_SET);
    bm_line(bm, clip, x[2], y[2], x[3], y[3], 0xff, LINOP_SET);
    bm_line(bm, clip, x[3], y[3], x[0], y[0], 0xff, LINOP_SET);
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj;
    int x[4], y[4];

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_CYAN;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    bm_put_string(&bm, &clip, 56, 8, "C64 GOLF - TERRAIN PROBE", BLTOP_SET);
    bm_put_string(&bm, &clip, 54, 184, "FAIRWAY WEDGE = PASS", BLTOP_SET);

    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    /* Background rough, manually drawn first. */
    project_quad(&proj,
                 -8.0, -3.2,  6.0,
                  8.0, -3.2,  6.0,
                  4.0,  0.8, 26.0,
                 -4.0,  0.8, 26.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_dither);
    outline_quad(&bm, &clip, x, y);

    /* Fairway wedge. */
    project_quad(&proj,
                 -4.2, -2.8,  7.0,
                  4.2, -2.8,  7.0,
                  1.4,  0.25, 24.0,
                 -1.4,  0.25, 24.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_solid);
    outline_quad(&bm, &clip, x, y);

    /* Left water patch. */
    project_quad(&proj,
                 -6.6, -1.9,  9.0,
                 -4.2, -1.8,  9.0,
                 -2.8, -0.45, 17.0,
                 -4.6, -0.55, 17.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_stripe);
    outline_quad(&bm, &clip, x, y);

    /* Right bunker patch. */
    project_quad(&proj,
                  3.1, -1.55, 11.0,
                  5.7, -1.45, 11.0,
                  4.0, -0.25, 18.0,
                  2.4, -0.35, 18.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_dots);
    outline_quad(&bm, &clip, x, y);

    /* Green near horizon. */
    project_quad(&proj,
                 -1.6, -0.05, 20.0,
                  1.6, -0.05, 20.0,
                  1.1,  0.45, 25.0,
                 -1.1,  0.45, 25.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_solid);
    outline_quad(&bm, &clip, x, y);

    while (1) {
    }

    return 0;
}
