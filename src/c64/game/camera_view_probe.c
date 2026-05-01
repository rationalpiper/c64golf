/*
 * camera_view_probe.c - manual camera/view matrix terrain proof
 *
 * This keeps the green/black painter-sort diagnostic style, but moves terrain
 * points into world space and transforms them through a manual look-at view
 * matrix before projection. No bm_put_string() calls are used.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <gfx/vector3d.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x5000)

#define MAX_VERTS 4
#define NUM_POLYS 6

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

struct TerrainPoly {
    float x[MAX_VERTS];
    float y[MAX_VERTS];
    float z[MAX_VERTS];
    int sx[MAX_VERTS];
    int sy[MAX_VERTS];
    const char * pattern;
    float avg_view_z;
};

static struct TerrainPoly polys[NUM_POLYS];
static char sort_order[NUM_POLYS];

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

static void set_poly(char i,
                     float x0, float y0, float z0,
                     float x1, float y1, float z1,
                     float x2, float y2, float z2,
                     float x3, float y3, float z3,
                     const char * pattern)
{
    polys[i].x[0] = x0; polys[i].y[0] = y0; polys[i].z[0] = z0;
    polys[i].x[1] = x1; polys[i].y[1] = y1; polys[i].z[1] = z1;
    polys[i].x[2] = x2; polys[i].y[2] = y2; polys[i].z[2] = z2;
    polys[i].x[3] = x3; polys[i].y[3] = y3; polys[i].z[3] = z3;
    polys[i].pattern = pattern;
}

static void init_polys(void)
{
    /* World space: X is lateral, Y is height, Z is down-course. */
    set_poly(0, -1.6, 0.0, 20.0,  1.6, 0.0, 20.0,
                1.1, 0.0, 25.0, -1.1, 0.0, 25.0, pat_solid);

    set_poly(1, -6.6, 0.0,  9.0, -4.0, 0.0,  9.0,
               -2.6, 0.0, 17.0, -4.8, 0.0, 17.0, pat_stripe);

    set_poly(2, -8.0, 0.0,  3.0,  8.0, 0.0,  3.0,
                4.0, 0.0, 28.0, -4.0, 0.0, 28.0, pat_dither);

    set_poly(3,  2.8, 0.0, 11.0,  5.9, 0.0, 11.0,
                4.0, 0.0, 18.0,  2.2, 0.0, 18.0, pat_dots);

    set_poly(4, -4.4, 0.0,  6.0,  4.4, 0.0,  6.0,
                1.5, 0.0, 24.0, -1.5, 0.0, 24.0, pat_solid);

    set_poly(5, -2.3, 0.0, 14.0,  2.3, 0.0, 14.0,
                1.4, 0.0, 22.0, -1.4, 0.0, 22.0, pat_clear);
}

static void project_polys(const Matrix4 * view, const Matrix4 * proj)
{
    char i, j;

    for (i = 0; i < NUM_POLYS; ++i)
    {
        float total_z = 0.0;

        for (j = 0; j < MAX_VERTS; ++j)
        {
            Vector3 p, view_p, projected;

            vec3_set(&p, polys[i].x[j], polys[i].y[j], polys[i].z[j]);
            vec3_mmulp(&view_p, view, &p);
            vec3_project(&projected, proj, &view_p);

            polys[i].sx[j] = clamp_screen_x(projected.v[0]);
            polys[i].sy[j] = clamp_screen_y(projected.v[1]);
            total_z += view_p.v[2];
        }

        polys[i].avg_view_z = total_z * 0.25;
    }
}

static void sort_back_to_front(void)
{
    char i, j;

    for (i = 0; i < NUM_POLYS; ++i)
        sort_order[i] = i;

    for (i = 1; i < NUM_POLYS; ++i)
    {
        char key = sort_order[i];
        float key_z = polys[key].avg_view_z;
        j = i - 1;

        while (j >= 0 && polys[sort_order[j]].avg_view_z < key_z)
        {
            sort_order[j + 1] = sort_order[j];
            --j;
        }

        sort_order[j + 1] = key;
    }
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
    int x0 = x, x1 = x + 5, x2 = x + 10;
    int y0 = y, y1 = y + 5, y2 = y + 10;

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
    }
}

static void draw_label(const Bitmap * bm, const ClipRect * clip, int x, int y, char label)
{
    int bx[4], by[4];

    bx[0] = x - 2;  by[0] = y - 8;
    bx[1] = x + 20; by[1] = y - 8;
    bx[2] = x + 20; by[2] = y + 8;
    bx[3] = x - 2;  by[3] = y + 8;
    bm_polygon_fill(bm, clip, bx, by, 4, pat_clear);

    draw_cross(bm, clip, x, y);
    draw_vector_letter(bm, clip, x + 6, y - 5, label);
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj, view;
    Vector3 cam_pos, cam_target, cam_up;
    char i;

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    vic.color_border = VCOL_LT_GREEN;
    vic.color_back = VCOL_BLACK;

    bm_init(&bm, BITMAP_BASE, 40, 25);
    bm_fill(&bm, 0x00);
    set_hires_colors(VCOL_GREEN, VCOL_BLACK);

    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 60.0);

    vec3_set(&cam_pos,    0.0, 5.0, -6.0);
    vec3_set(&cam_target, 0.0, 0.0, 16.0);
    vec3_set(&cam_up,     0.0, 1.0,  0.0);
    build_view_matrix(&view, &cam_pos, &cam_target, &cam_up);

    init_polys();
    project_polys(&view, &proj);
    sort_back_to_front();

    bm_line(&bm, &clip, 0, 100, 319, 100, 0x88, LINOP_SET);
    bm_line(&bm, &clip, 160, 24, 160, 176, 0x88, LINOP_SET);

    for (i = 0; i < NUM_POLYS; ++i)
    {
        char pi = sort_order[i];
        bm_polygon_fill(&bm, &clip, polys[pi].sx, polys[pi].sy, 4, polys[pi].pattern);
        outline_quad(&bm, &clip, polys[pi].sx, polys[pi].sy);
    }

    draw_label(&bm, &clip, 156, 134, 'F');
    draw_label(&bm, &clip, 166,  82, 'G');
    draw_label(&bm, &clip,  80, 131, 'W');
    draw_label(&bm, &clip, 229, 126, 'B');

    while (1) {
    }

    return 0;
}
