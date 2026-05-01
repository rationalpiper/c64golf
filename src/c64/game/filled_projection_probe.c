/*
 * filled_projection_probe.c - projected 3D polygon fill test
 *
 * This is the next step after projection_probe.c. It still avoids a custom
 * camera/view matrix and painter sorting. Points are simple view-space
 * coordinates, projected through Oscar64 vector3d, then filled as quads.
 *
 * Expected output:
 *   - title text at top
 *   - large dithered far quad
 *   - smaller solid near quad centered over it
 *   - outline/depth guide lines around the quads
 *
 * If this works, the next graphics risk is terrain/camera setup and sorting,
 * not vector projection or polygon fill in isolation.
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
    int farx[4], fary[4];
    int midx[4], midy[4];
    int nearx[4], neary[4];

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_PURPLE;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    bm_put_string(&bm, &clip, 38, 8, "C64 GOLF - FILLED 3D PROBE", BLTOP_SET);
    bm_put_string(&bm, &clip, 60, 184, "3 FILLED QUADS = PASS", BLTOP_SET);

    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    project_point(&proj, -5.0, -2.6, 20.0, &farx[0], &fary[0]);
    project_point(&proj,  5.0, -2.6, 20.0, &farx[1], &fary[1]);
    project_point(&proj,  5.0,  2.6, 20.0, &farx[2], &fary[2]);
    project_point(&proj, -5.0,  2.6, 20.0, &farx[3], &fary[3]);

    project_point(&proj, -3.6, -2.0, 13.0, &midx[0], &midy[0]);
    project_point(&proj,  3.6, -2.0, 13.0, &midx[1], &midy[1]);
    project_point(&proj,  3.6,  2.0, 13.0, &midx[2], &midy[2]);
    project_point(&proj, -3.6,  2.0, 13.0, &midx[3], &midy[3]);

    project_point(&proj, -2.2, -1.2,  8.0, &nearx[0], &neary[0]);
    project_point(&proj,  2.2, -1.2,  8.0, &nearx[1], &neary[1]);
    project_point(&proj,  2.2,  1.2,  8.0, &nearx[2], &neary[2]);
    project_point(&proj, -2.2,  1.2,  8.0, &nearx[3], &neary[3]);

    bm_polygon_fill(&bm, &clip, farx, fary, 4, pat_dither);
    bm_polygon_fill(&bm, &clip, midx, midy, 4, pat_stripe);
    bm_polygon_fill(&bm, &clip, nearx, neary, 4, pat_solid);

    outline_quad(&bm, &clip, farx, fary);
    outline_quad(&bm, &clip, midx, midy);
    outline_quad(&bm, &clip, nearx, neary);

    bm_line(&bm, &clip, nearx[0], neary[0], farx[0], fary[0], 0xff, LINOP_SET);
    bm_line(&bm, &clip, nearx[1], neary[1], farx[1], fary[1], 0xff, LINOP_SET);
    bm_line(&bm, &clip, nearx[2], neary[2], farx[2], fary[2], 0xff, LINOP_SET);
    bm_line(&bm, &clip, nearx[3], neary[3], farx[3], fary[3], 0xff, LINOP_SET);

    while (1) {
    }

    return 0;
}
