/*
 * terrain_landmark_probe.c - labeled projected terrain calibration test
 *
 * This follows terrain_probe.c but adds stable reference lines and landmark
 * letters so hardware deviations can be reported unambiguously.
 *
 * Expected output:
 *   - dashed-looking center/horizon reference lines
 *   - terrain wedge and side patches
 *   - vector-drawn labels F, G, W, B, L, R
 *
 * Report whether each label appears in the expected region.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <gfx/vector3d.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x5000)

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

static const char pat_clear[8] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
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

static void draw_cross(const Bitmap * bm, const ClipRect * clip, int x, int y)
{
    bm_line(bm, clip, x - 3, y, x + 3, y, 0xff, LINOP_SET);
    bm_line(bm, clip, x, y - 3, x, y + 3, 0xff, LINOP_SET);
}

static void draw_vector_letter(const Bitmap * bm, const ClipRect * clip,
                               int x, int y, char letter)
{
    int x0 = x;
    int x1 = x + 5;
    int x2 = x + 10;
    int y0 = y;
    int y1 = y + 5;
    int y2 = y + 10;

    switch (letter)
    {
    case 'F':
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y0, x2, y0, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y1, x1, y1, 0xff, LINOP_SET);
        break;

    case 'G':
        bm_line(bm, clip, x2, y0, x0, y0, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y2, x2, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y2, x2, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y1, x1, y1, 0xff, LINOP_SET);
        break;

    case 'W':
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y2, x1, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x1, y1, x2, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y2, x2, y0, 0xff, LINOP_SET);
        break;

    case 'B':
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y0, x1, y0, 0xff, LINOP_SET);
        bm_line(bm, clip, x1, y0, x2, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y1, x1, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x1, y1, x2, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y2, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y1, x1, y1, 0xff, LINOP_SET);
        break;

    case 'L':
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y2, x2, y2, 0xff, LINOP_SET);
        break;

    case 'R':
        bm_line(bm, clip, x0, y0, x0, y2, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y0, x1, y0, 0xff, LINOP_SET);
        bm_line(bm, clip, x1, y0, x2, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x2, y1, x0, y1, 0xff, LINOP_SET);
        bm_line(bm, clip, x0, y1, x2, y2, 0xff, LINOP_SET);
        break;
    }
}

static void draw_label(const Bitmap * bm, const ClipRect * clip,
                       const Matrix4 * proj, float x, float y, float z,
                       char label)
{
    int sx, sy;
    int bx[4], by[4];

    project_point(proj, x, y, z, &sx, &sy);

    bx[0] = sx - 2; by[0] = sy - 8;
    bx[1] = sx + 20; by[1] = sy - 8;
    bx[2] = sx + 20; by[2] = sy + 8;
    bx[3] = sx - 2; by[3] = sy + 8;
    bm_polygon_fill(bm, clip, bx, by, 4, pat_clear);

    draw_cross(bm, clip, sx, sy);
    draw_vector_letter(bm, clip, sx + 6, sy - 5, label);
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj;
    int x[4], y[4];

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_LT_BLUE;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_WHITE, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    bm_line(&bm, &clip, 0, 100, 319, 100, 0x88, LINOP_SET);
    bm_line(&bm, &clip, 160, 24, 160, 176, 0x88, LINOP_SET);

    project_quad(&proj,
                 -8.0, -3.2,  6.0,
                  8.0, -3.2,  6.0,
                  4.0,  0.8, 26.0,
                 -4.0,  0.8, 26.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_dither);
    outline_quad(&bm, &clip, x, y);

    project_quad(&proj,
                 -4.2, -2.8,  7.0,
                  4.2, -2.8,  7.0,
                  1.4,  0.25, 24.0,
                 -1.4,  0.25, 24.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_solid);
    outline_quad(&bm, &clip, x, y);

    project_quad(&proj,
                 -6.6, -1.9,  9.0,
                 -4.2, -1.8,  9.0,
                 -2.8, -0.45, 17.0,
                 -4.6, -0.55, 17.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_stripe);
    outline_quad(&bm, &clip, x, y);

    project_quad(&proj,
                  3.1, -1.55, 11.0,
                  5.7, -1.45, 11.0,
                  4.0, -0.25, 18.0,
                  2.4, -0.35, 18.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_dots);
    outline_quad(&bm, &clip, x, y);

    project_quad(&proj,
                 -1.6, -0.05, 20.0,
                  1.6, -0.05, 20.0,
                  1.1,  0.45, 25.0,
                 -1.1,  0.45, 25.0,
                 x, y);
    bm_polygon_fill(&bm, &clip, x, y, 4, pat_solid);
    outline_quad(&bm, &clip, x, y);

    draw_label(&bm, &clip, &proj,  0.0, -1.35, 11.0, 'F');
    draw_label(&bm, &clip, &proj,  0.0,  0.20, 22.0, 'G');
    draw_label(&bm, &clip, &proj, -4.9, -1.25, 12.0, 'W');
    draw_label(&bm, &clip, &proj,  4.0, -0.95, 14.0, 'B');
    draw_label(&bm, &clip, &proj, -3.2,  0.35, 24.0, 'L');
    draw_label(&bm, &clip, &proj,  3.2,  0.35, 24.0, 'R');

    while (1) {
    }

    return 0;
}
