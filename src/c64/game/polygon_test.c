/*
 * polygon_test.c — 3D Polygon Rendering Proof-of-Concept
 *
 * Build:
 *   & "C:\Program Files\oscar64\bin\oscar64.exe" -O2 -o=build\polygon_test.prg src\c64\game\polygon_test.c
 *
 * Expected visual output on C64U:
 *   - Hires bitmap mode (320x200), clean black background
 *   - Title "C64 GOLF - POLYGON TEST" rendered as text on the bitmap
 *   - 7 filled polygons representing golf course terrain shapes:
 *     1. ROUGH       — large background area (dithered pattern, far)
 *     2. FAIRWAY     — elongated strip down the middle (solid fill)
 *     3. WATER HAZARD — polygon on the left (striped pattern)
 *     4. BUNKER      — polygon on the right (dotted pattern)
 *     5. CART PATH   — narrow strip on far right (dithered)
 *     6. TEE BOX     — small rectangle near bottom (solid fill)
 *     7. GREEN       — polygon near top center (dense fill)
 *   - At least 2 overlap pairs visible:
 *     * Fairway overlaps rough (fairway is closer)
 *     * Green overlaps fairway (green is closer)
 *   - Background areas are clean (no garbage pixels)
 *
 * Proves: Oscar64's <gfx/vector3d.h> 3D math works (mat4_make_perspective,
 *         vec3_project), <gfx/bitmap.h> polygon fill works,
 *         painter's algorithm produces correct depth ordering.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/vector3d.h>
#include <gfx/bitmap.h>
#include <string.h>

/* ------------------------------------------------------------------
 * Memory layout for hires bitmap
 * VIC bank 1 (0x4000-0x7FFF)
 * Bitmap at 0x6000, screen color RAM at 0x4000.
 *
 * The first version used bitmap memory at 0x2000. That overlaps this
 * proof program once Oscar64 links in the 3D/bitmap helpers, so the
 * first bitmap clear could overwrite live code and drop back to BASIC.
 * ------------------------------------------------------------------ */
#define BITMAP_BASE  ((char *)0x6000)
#define SCREEN_BASE  ((char *)0x4000)

/* ------------------------------------------------------------------
 * Fill patterns (8 bytes each, tiled vertically)
 * In hires mode: set bits = foreground color, clear bits = background
 * ------------------------------------------------------------------ */

/* Solid fill — all bits set */
static const char pat_solid[8] = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

/* Dithered (checkerboard) pattern */
static const char pat_dither[8] = {
    0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55
};

/* Horizontal stripe pattern */
static const char pat_hstripe[8] = {
    0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00
};

/* Light dot pattern */
static const char pat_dots[8] = {
    0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00
};

/* Dense fill — 75% density */
static const char pat_dense[8] = {
    0xff, 0xaa, 0xff, 0x55, 0xff, 0xaa, 0xff, 0x55
};

/* ------------------------------------------------------------------
 * Polygon definition
 * ------------------------------------------------------------------ */
#define MAX_VERTS 6
#define NUM_POLYS 7

struct Polygon3D {
    Vector3       verts[MAX_VERTS];
    char          num_verts;
    const char *  pattern;
    float         avg_depth;
};

static struct Polygon3D polys[NUM_POLYS];

/* ------------------------------------------------------------------
 * Build a look-at view matrix manually.
 * Avoids mat4_make_view which has a bug in Oscar64 (mat4_invert
 * called with wrong arg count).
 *
 * We construct the view matrix directly as a rotation + translation
 * without calling mat4_invert (which is expensive on 6502 anyway).
 * ------------------------------------------------------------------ */
static void build_view_matrix(Matrix4 * m, const Vector3 * pos,
                              const Vector3 * target, const Vector3 * up)
{
    Vector3 fwd, right, rup;

    /* Forward = normalize(target - pos) */
    vec3_diff(&fwd, target, pos);
    vec3_norm(&fwd);

    /* Right = normalize(up × forward) */
    vec3_xmul(&right, up, &fwd);
    vec3_norm(&right);

    /* Recalculated up = forward × right */
    vec3_xmul(&rup, &fwd, &right);

    /* Build view matrix directly (rotation transpose + translation):
     * View matrix = R^T * T(-pos)
     * Where R columns are right, rup, fwd
     * R^T rows are right, rup, fwd
     * Combined in column-major order for Oscar64: */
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

    /* Translation: -dot(axis, pos) for each row */
    m->m[12] = -(right.v[0] * pos->v[0] + right.v[1] * pos->v[1] + right.v[2] * pos->v[2]);
    m->m[13] = -(rup.v[0] * pos->v[0] + rup.v[1] * pos->v[1] + rup.v[2] * pos->v[2]);
    m->m[14] = -(fwd.v[0] * pos->v[0] + fwd.v[1] * pos->v[1] + fwd.v[2] * pos->v[2]);
    m->m[15] = 1.0;
}

/* Initialize all 7 terrain polygons in 3D world space.
 * Camera looks along +Z axis from origin. Ground plane is Y=0.
 * Overlapping depth pairs:
 *   - Rough (far) partially behind Fairway (mid)
 *   - Fairway (mid) partially behind Green (near) */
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

    /* POLYGON 4: CART PATH (far right, Z=11..19) */
    polys[4].num_verts = 4;
    vec3_set(&polys[4].verts[0],  5.5, 0.0, 11.0);
    vec3_set(&polys[4].verts[1],  6.5, 0.0, 11.0);
    vec3_set(&polys[4].verts[2],  6.5, 0.0, 19.0);
    vec3_set(&polys[4].verts[3],  5.5, 0.0, 19.0);
    polys[4].pattern = pat_dense;

    /* POLYGON 5: TEE BOX (near, Z=8..10) */
    polys[5].num_verts = 4;
    vec3_set(&polys[5].verts[0], -1.0, 0.0,  8.0);
    vec3_set(&polys[5].verts[1],  1.0, 0.0,  8.0);
    vec3_set(&polys[5].verts[2],  1.0, 0.0, 10.0);
    vec3_set(&polys[5].verts[3], -1.0, 0.0, 10.0);
    polys[5].pattern = pat_solid;

    /* POLYGON 6: GREEN (overlaps fairway, Z=10..13) */
    polys[6].num_verts = 6;
    vec3_set(&polys[6].verts[0], -1.5, 0.0, 10.0);
    vec3_set(&polys[6].verts[1],  0.0, 0.0,  9.5);
    vec3_set(&polys[6].verts[2],  1.5, 0.0, 10.0);
    vec3_set(&polys[6].verts[3],  2.0, 0.0, 12.0);
    vec3_set(&polys[6].verts[4],  0.0, 0.0, 13.0);
    vec3_set(&polys[6].verts[5], -2.0, 0.0, 12.0);
    polys[6].pattern = pat_dense;
}

/* ------------------------------------------------------------------
 * Set color RAM for hires bitmap
 * Each 8x8 cell: foreground (high nybble), background (low nybble)
 * ------------------------------------------------------------------ */
static void set_color_ram(char fg, char bg)
{
    char color = (fg << 4) | bg;
    char * screen = SCREEN_BASE;
    int i;
    for (i = 0; i < 1000; i++)
        screen[i] = color;
}

/* ------------------------------------------------------------------
 * Sorting indices and sort routine (painter's algorithm)
 * ------------------------------------------------------------------ */
static char sort_order[NUM_POLYS];

static void sort_back_to_front(void)
{
    char i, j;

    for (i = 0; i < NUM_POLYS; i++)
        sort_order[i] = i;

    /* Insertion sort: largest avg_depth first (furthest drawn first) */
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
 * MAIN
 * ------------------------------------------------------------------ */
int main(void)
{
    Bitmap bm;
    ClipRect clip;
    Matrix4 proj, view, vp;
    Vector3 cam_pos, cam_target, cam_up;
    char i, j;
    int sx[MAX_VERTS], sy[MAX_VERTS];

    /* Install memory map trampoline for IRQ compatibility */
    mmap_trampoline();

    /* Switch to hires bitmap mode (320x200, 2 colors per 8x8 cell) */
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);

    /* Set border and background colors */
    vic.color_border = VCOL_BLACK;
    vic.color_back   = VCOL_BLACK;

    /* Initialize bitmap: 40 char cells wide × 25 tall */
    bm_init(&bm, BITMAP_BASE, 40, 25);

    /* Clear bitmap (clean black background) */
    bm_fill(&bm, 0x00);

    /* Color RAM: white foreground on black background */
    set_color_ram(VCOL_WHITE, VCOL_BLACK);

    /* Full-screen clipping rectangle */
    clip.left   = 0;
    clip.top    = 0;
    clip.right  = 320;
    clip.bottom = 200;

    /* ---- Initialize terrain polygons ---- */
    init_polygons();

    /* ---- Camera setup ----
     * Elevated behind the scene, looking forward along +Z */
    vec3_set(&cam_pos,    0.0, 6.0, 2.0);
    vec3_set(&cam_target, 0.0, 0.0, 15.0);
    vec3_set(&cam_up,     0.0, 1.0, 0.0);

    /* Build view matrix (workaround for mat4_make_view bug) */
    build_view_matrix(&view, &cam_pos, &cam_target, &cam_up);

    /* Perspective projection: ~60° FOV, aspect 1.6, near 1.0, far 50.0 */
    mat4_make_perspective(&proj, 1.05, 1.6, 1.0, 50.0);

    /* Combine view × projection */
    vp = view;
    mat4_mmul(&vp, &proj);

    /* ---- Compute avg depth for each polygon ---- */
    for (i = 0; i < NUM_POLYS; i++)
    {
        float total_z = 0.0;
        for (j = 0; j < polys[i].num_verts; j++)
        {
            Vector3 projected;
            vec3_project(&projected, &vp, &polys[i].verts[j]);
            total_z += projected.v[2];
        }
        polys[i].avg_depth = total_z / (float)polys[i].num_verts;
    }

    /* ---- Sort back-to-front (painter's algorithm) ---- */
    sort_back_to_front();

    /* ---- Render polygons ---- */
    for (i = 0; i < NUM_POLYS; i++)
    {
        char pi = sort_order[i];
        struct Polygon3D * p = &polys[pi];

        for (j = 0; j < p->num_verts; j++)
        {
            Vector3 projected;
            vec3_project(&projected, &vp, &p->verts[j]);
            /* Map NDC to screen: x [-1..1] → [0..319], y [-1..1] → [199..0] */
            sx[j] = (int)((projected.v[0] + 1.0) * 160.0);
            sy[j] = (int)((1.0 - projected.v[1]) * 100.0);
        }

        bm_polygon_fill(&bm, &clip, sx, sy, p->num_verts, p->pattern);
    }

    /* ---- Title label ---- */
    bm_put_string(&bm, &clip, 68, 4, "C64 GOLF - POLYGON TEST", BLTOP_SET);

    /* ---- Halt ---- */
    while (1) { }

    return 0;
}
