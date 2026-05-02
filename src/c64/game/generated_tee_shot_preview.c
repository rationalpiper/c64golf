/*
 * generated_tee_shot_preview.c
 *
 * Standard-hires tee-shot visual preview built from the current generated
 * course-model draw list. This deliberately reuses the validated generated
 * hole probe data and renderer, but skips the timing tables so hardware/VICE
 * testing starts directly from a visible preview marker.
 *
 * Strict phase constraints: no AFLI, no REU, no split-screen, no tree stamps,
 * and no golfer animation.
 */

#define DEBUG_WIREFRAME 1
#define main generated_hole_timing_main
#include "generated_hole_standard_hires_probe.c"
#undef main

static void print_preview_start_screen(void)
{
    show_text_screen();
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(4, 1, "TEE SHOT PREVIEW BUILD 4");
    textcolor(COLOR_CYAN);
    print_at(4, 4, "GENERATED COURSE VIEW");
    textcolor(COLOR_LT_GREY);
    print_at(0, 7, "STANDARD HIRES ONLY");
    print_at(0, 9, "NO AFLI REU SPLIT TREES GOLFER");
    print_at(0, 12, "REAL CAMERA WIREFRAME EXPORT");
    print_at(0, 15, "KEYS CYCLE 300 / 450 / 600 POLYS");
    print_at(0, 20, "PRESS ANY KEY FOR TEE SHOT");
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    char level = 2;
    char key_was_down = 0;

    mmap_trampoline();
    bm_init(&bm, BITMAP_BASE, 40, 25);
    clip.left = 0;
    clip.top = 0;
    clip.right = 320;
    clip.bottom = 200;

    print_preview_start_screen();
    getch();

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
