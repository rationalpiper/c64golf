/*
 * afli_reu_4x2_bitmap_color_simple_probe.c - simplified staged AFLI 4x2
 * bitmap+color REU restore
 *
 * Gate 2 follow-up from afli_sprite_animation_timing_probe.c:
 * - Keep D012-derived D011 y-scroll timing.
 * - Keep compact D018 page switching across the 8 AFLI screen RAM banks.
 * - Replace the busy left-edge/stress content with a simple diagnostic scene.
 * - Preserve valid sprite pointers across all 8 AFLI screen RAM pages.
 * - Preserve valid sprite pointers across all eight AFLI screen RAM pages, but
 *   keep sprites disabled so the restore rectangle is the only moving concern.
 * - Keep the staged REU STASH/FETCH proof for a 4x2 visible-cell rectangle's
 *   AFLI screen-page color bytes. The live screen pages are copied through
 *   ordinary RAM; REU never STASHes directly from live screen pages.
 * - Keep the matching 4x2 visible-cell bitmap bytes through a separate ordinary
 *   RAM staging buffer before STASH/FETCH. REU never STASHes directly from
 *   live AFLI bitmap memory for this combined rectangle.
 * - The screen should read by eye as:
 *   left checker block = temporary marker sample,
 *   right bright block = restored 4x2 bitmap+screen-page target.
 * - No sprite multiplexer, full-region restore, gameplay baking system, or
 *   bitmap stamps.
 *
 * Build with -dNUM_IRQS=4.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0a00, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>
#include <c64/reu.h>

#include <c64/rasterirq.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

#define SPRITE_GOLFER_ADDR ((char *)0x7f40)
#define SPRITE_BALL_ADDR ((char *)0x7f80)
#define SPRITE_FLAG_ADDR ((char *)0x7fc0)
#define SPRITE_GOLFER_BLOCK 0xfd
#define SPRITE_BALL_BLOCK 0xfe
#define SPRITE_FLAG_BLOCK 0xff

#define PHASE_AIMING 0
#define PHASE_SWING_PRE 1
#define PHASE_SWING_POST 2
#define PHASE_BALL_FLIGHT 3
#define START_PHASE PHASE_AIMING
#define PHASE_FRAMES 96
#define ANIM_FRAME_TICKS 8

#define REU_BAKE_BASE 0x020000UL
#define REU_BAKE_COLOR_ADDR (REU_BAKE_BASE + 0x0100UL)
#define REU_BAKE_BITMAP_RECT_ADDR (REU_BAKE_BASE + 0x0200UL)

#define COLOR_RECT_COL 28
#define COLOR_RECT_ROW 6
#define COLOR_RECT_COLS 4
#define COLOR_RECT_ROWS 2
#define COLOR_RECT_CELLS (COLOR_RECT_COLS * COLOR_RECT_ROWS)
#define COLOR_STAGE_BYTES (COLOR_RECT_CELLS * 8)
#define COLOR_STAGE_ADDR ((char *)0x3000)

#define BITMAP_RECT_COL COLOR_RECT_COL
#define BITMAP_RECT_ROW COLOR_RECT_ROW
#define BITMAP_RECT_COLS COLOR_RECT_COLS
#define BITMAP_RECT_ROWS COLOR_RECT_ROWS
#define BITMAP_RECT_CELLS COLOR_RECT_CELLS
#define BITMAP_STAGE_BYTES (BITMAP_RECT_CELLS * 8)
#define BITMAP_STAGE_ADDR ((char *)0x3100)

#define D011_NORMAL (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL | 3)
#define D018_BITMAP_6000 0x08

RIRQCode top_irq, kernel_irq, bottom_irq, final_irq;

static const char stripe_colors[8] = {
    VCOL_WHITE,
    VCOL_YELLOW,
    VCOL_LT_GREEN,
    VCOL_CYAN,
    VCOL_LT_BLUE,
    VCOL_PURPLE,
    VCOL_LT_RED,
    VCOL_ORANGE
};

static const char sprite_golfer_placeholder[63] = {
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0x7e, 0x00,
    0x01, 0xff, 0x80,
    0x03, 0xff, 0xc0,
    0x03, 0xff, 0xc0,
    0x01, 0xff, 0x80,
    0x00, 0xff, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x66, 0x00,
    0x00, 0x66, 0x00,
    0x00, 0xe7, 0x00,
    0x01, 0xc3, 0x80,
    0x03, 0x81, 0xc0,
    0x07, 0x00, 0xe0,
    0x0e, 0x00, 0x70,
    0x1c, 0x00, 0x38
};

static const char sprite_golfer_swing_a[63] = {
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0xff, 0x00,
    0x01, 0xff, 0x80,
    0x03, 0xdb, 0xc0,
    0x07, 0x99, 0xe0,
    0x0f, 0x18, 0xf0,
    0x1e, 0x18, 0x78,
    0x3c, 0x18, 0x3c,
    0x78, 0x18, 0x1e,
    0x00, 0x7e, 0x00,
    0x00, 0x66, 0x00,
    0x00, 0x66, 0x00,
    0x00, 0xe7, 0x00,
    0x01, 0xc3, 0x80,
    0x03, 0x81, 0xc0,
    0x07, 0x00, 0xe0,
    0x0e, 0x00, 0x70,
    0x1c, 0x00, 0x38
};

static const char sprite_golfer_swing_b[63] = {
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0xff, 0x00,
    0x01, 0xff, 0x80,
    0x03, 0xdb, 0xc0,
    0x03, 0x99, 0xc0,
    0x01, 0x18, 0x80,
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0xff, 0x00,
    0x01, 0xe7, 0x80,
    0x03, 0xc3, 0xc0,
    0x07, 0x81, 0xe0,
    0x0f, 0x00, 0xf0,
    0x1e, 0x00, 0x78,
    0x3c, 0x00, 0x3c,
    0x78, 0x00, 0x1e,
    0xf0, 0x00, 0x0f
};

static const char sprite_golfer_swing_c[63] = {
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0xff, 0x00,
    0x01, 0xff, 0x80,
    0x03, 0xdb, 0xc0,
    0x07, 0x99, 0xe0,
    0x0f, 0x18, 0xf0,
    0x1e, 0x18, 0x78,
    0x3c, 0x18, 0x3c,
    0x78, 0x18, 0x1e,
    0xf0, 0x18, 0x0f,
    0x00, 0x66, 0x00,
    0x00, 0x66, 0x00,
    0x00, 0xe7, 0x00,
    0x01, 0xc3, 0x80,
    0x03, 0x81, 0xc0,
    0x07, 0x00, 0xe0,
    0x0e, 0x00, 0x70,
    0x1c, 0x00, 0x38
};

static const char sprite_ball_placeholder[63] = {
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00
};

static const char sprite_ball_pulse[63] = {
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0xff, 0x00,
    0x01, 0xff, 0x80,
    0x01, 0xff, 0x80,
    0x01, 0xff, 0x80,
    0x00, 0xff, 0x00,
    0x00, 0x7e, 0x00,
    0x00, 0x3c, 0x00,
    0x00, 0x18, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00,
    0x00, 0x00, 0x00
};

static const char sprite_flag_placeholder[63] = {
    0x00, 0x10, 0x00,
    0x00, 0x1f, 0xf0,
    0x00, 0x1f, 0xe0,
    0x00, 0x1f, 0xc0,
    0x00, 0x1f, 0x80,
    0x00, 0x1f, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x10, 0x00,
    0x00, 0x7c, 0x00,
    0x00, 0xfe, 0x00,
    0x01, 0xff, 0x00
};

static void force_1mhz(void)
{
    *(volatile char *)0xd031 = 0;
}

static void disable_cia_irqs(void)
{
    *(volatile char *)0xdc0d = 0x7f;
    *(volatile char *)0xdd0d = 0x7f;
    (void)*(volatile char *)0xdc0d;
    (void)*(volatile char *)0xdd0d;
}

static void copy_sprite(char * dest, const char * src)
{
    char i;

    for (i = 0; i < 63; ++i)
        dest[i] = src[i];

    dest[63] = 0;
}

static void copy_live_color_rect_to_stage(void)
{
    char page;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));
        char row;
        char cell;

        for (row = 0; row < COLOR_RECT_ROWS; ++row)
        {
            int live_index = ((COLOR_RECT_ROW + row) * 40) + COLOR_RECT_COL;
            char stage_index = (page * COLOR_RECT_CELLS) + (row * COLOR_RECT_COLS);

            for (cell = 0; cell < COLOR_RECT_COLS; ++cell)
                COLOR_STAGE_ADDR[stage_index + cell] =
                    screen[live_index + cell];
        }
    }
}

static void copy_stage_to_live_color_rect(void)
{
    char page;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));
        char row;
        char cell;

        for (row = 0; row < COLOR_RECT_ROWS; ++row)
        {
            int live_index = ((COLOR_RECT_ROW + row) * 40) + COLOR_RECT_COL;
            char stage_index = (page * COLOR_RECT_CELLS) + (row * COLOR_RECT_COLS);

            for (cell = 0; cell < COLOR_RECT_COLS; ++cell)
                screen[live_index + cell] =
                    COLOR_STAGE_ADDR[stage_index + cell];
        }
    }
}

static void stash_color_rect_to_reu(void)
{
    copy_live_color_rect_to_stage();
    reu_store(REU_BAKE_COLOR_ADDR, COLOR_STAGE_ADDR, COLOR_STAGE_BYTES);
}

static void fetch_color_rect_from_reu(void)
{
    reu_load(REU_BAKE_COLOR_ADDR, COLOR_STAGE_ADDR, COLOR_STAGE_BYTES);
    copy_stage_to_live_color_rect();
}

static void copy_live_bitmap_rect_to_stage(void)
{
    char row;
    char cell;
    char byte_row;

    for (row = 0; row < BITMAP_RECT_ROWS; ++row)
    {
        int live_index = ((BITMAP_RECT_ROW + row) * 40) + BITMAP_RECT_COL;
        char stage_index = row * BITMAP_RECT_COLS * 8;

        for (cell = 0; cell < BITMAP_RECT_COLS; ++cell)
        {
            char * live_cell = (char *)(0x6000 + ((live_index + cell) * 8));
            char stage_cell = stage_index + (cell * 8);

            for (byte_row = 0; byte_row < 8; ++byte_row)
                BITMAP_STAGE_ADDR[stage_cell + byte_row] = live_cell[byte_row];
        }
    }
}

static void copy_stage_to_live_bitmap_rect(void)
{
    char row;
    char cell;
    char byte_row;

    for (row = 0; row < BITMAP_RECT_ROWS; ++row)
    {
        int live_index = ((BITMAP_RECT_ROW + row) * 40) + BITMAP_RECT_COL;
        char stage_index = row * BITMAP_RECT_COLS * 8;

        for (cell = 0; cell < BITMAP_RECT_COLS; ++cell)
        {
            char * live_cell = (char *)(0x6000 + ((live_index + cell) * 8));
            char stage_cell = stage_index + (cell * 8);

            for (byte_row = 0; byte_row < 8; ++byte_row)
                live_cell[byte_row] = BITMAP_STAGE_ADDR[stage_cell + byte_row];
        }
    }
}

static void stash_bitmap_rect_to_reu(void)
{
    copy_live_bitmap_rect_to_stage();
    reu_store(REU_BAKE_BITMAP_RECT_ADDR, BITMAP_STAGE_ADDR, BITMAP_STAGE_BYTES);
}

static void fetch_bitmap_rect_from_reu(void)
{
    reu_load(REU_BAKE_BITMAP_RECT_ADDR, BITMAP_STAGE_ADDR, BITMAP_STAGE_BYTES);
    copy_stage_to_live_bitmap_rect();
}

static void draw_color_marker(void)
{
    char page;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));
        char row;
        char cell;

        for (row = 0; row < COLOR_RECT_ROWS; ++row)
        {
            int live_index = ((COLOR_RECT_ROW + row) * 40) + COLOR_RECT_COL;

            for (cell = 0; cell < COLOR_RECT_COLS; ++cell)
            {
                char fg = ((row + cell) & 1) ? VCOL_RED : VCOL_CYAN;
                char bg = VCOL_BLACK;

                screen[live_index + cell] = (fg << 4) | bg;
            }
        }
    }
}

static void draw_restored_color_rect(void)
{
    char page;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));
        char row;
        char cell;

        for (row = 0; row < COLOR_RECT_ROWS; ++row)
        {
            int live_index = ((COLOR_RECT_ROW + row) * 40) + COLOR_RECT_COL;

            for (cell = 0; cell < COLOR_RECT_COLS; ++cell)
            {
                char fg = VCOL_WHITE;
                char bg = VCOL_BLACK;

                screen[live_index + cell] = (fg << 4) | bg;
            }
        }
    }
}

static void draw_bitmap_rect_marker(void)
{
    char row;
    char cell;
    char byte_row;

    for (row = 0; row < BITMAP_RECT_ROWS; ++row)
    {
        int live_index = ((BITMAP_RECT_ROW + row) * 40) + BITMAP_RECT_COL;

        for (cell = 0; cell < BITMAP_RECT_COLS; ++cell)
        {
            char * live_cell = (char *)(0x6000 + ((live_index + cell) * 8));

            for (byte_row = 0; byte_row < 8; ++byte_row)
                live_cell[byte_row] = 0x00;
        }
    }
}

static void draw_restored_bitmap_rect(void)
{
    char row;
    char cell;
    char byte_row;

    for (row = 0; row < BITMAP_RECT_ROWS; ++row)
    {
        int live_index = ((BITMAP_RECT_ROW + row) * 40) + BITMAP_RECT_COL;

        for (cell = 0; cell < BITMAP_RECT_COLS; ++cell)
        {
            char * live_cell = (char *)(0x6000 + ((live_index + cell) * 8));

            for (byte_row = 0; byte_row < 8; ++byte_row)
                live_cell[byte_row] = 0xff;
        }
    }
}

static void draw_temp_sample_block(void)
{
    char row;
    char cell;
    char byte_row;

    for (row = 0; row < BITMAP_RECT_ROWS; ++row)
    {
        int live_index = ((BITMAP_RECT_ROW + row) * 40) + (COLOR_RECT_COL - 6);

        for (cell = 0; cell < BITMAP_RECT_COLS; ++cell)
        {
            char * live_cell = (char *)(0x6000 + ((live_index + cell) * 8));

            for (byte_row = 0; byte_row < 8; ++byte_row)
                live_cell[byte_row] = 0xff;
        }
    }

    for (row = 0; row < COLOR_RECT_ROWS; ++row)
    {
        for (cell = 0; cell < COLOR_RECT_COLS; ++cell)
        {
            char page;

            for (page = 0; page < 8; ++page)
            {
                char * screen = (char *)(0x4000 + ((unsigned)page << 10));
                int live_index = ((COLOR_RECT_ROW + row) * 40) +
                    (COLOR_RECT_COL - 6) + cell;

                screen[live_index] = ((cell & 1) ? VCOL_RED : VCOL_CYAN) << 4;
            }
        }
    }
}

static void fill_bitmap(void)
{
    char * bm = BITMAP_BASE;
    int cell;
    char row;

    for (cell = 0; cell < 1000; ++cell)
    {
        char col = cell % 40;
        char row_cell = cell / 40;
        char byte = 0x00;

        if (row_cell == 3 && col >= 8 && col < 32)
            byte = 0xff;
        else if (row_cell >= 10 && row_cell <= 12 && col >= 8 && col < 32)
            byte = 0x18;

        for (row = 0; row < 8; ++row)
            bm[cell * 8 + row] = byte;
    }

    draw_temp_sample_block();
}

static void fill_screen_pages(void)
{
    char page;
    int i;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));

        for (i = 0; i < 1000; ++i)
        {
            char col = i % 40;
            char row = i / 40;
            char fg = stripe_colors[(page + row) & 7];
            char bg = VCOL_BLACK;

            if (row == 3 && col >= 8 && col < 32)
                bg = VCOL_BLUE;
            else if (row >= 10 && row <= 12 && col >= 8 && col < 32)
                fg = stripe_colors[(page + col) & 7];

            screen[i] = (fg << 4) | bg;
        }

        screen[1016] = SPRITE_GOLFER_BLOCK;
        screen[1017] = SPRITE_GOLFER_BLOCK;
        screen[1018] = SPRITE_GOLFER_BLOCK;
        screen[1019] = SPRITE_GOLFER_BLOCK;
        screen[1020] = SPRITE_GOLFER_BLOCK;
        screen[1021] = SPRITE_GOLFER_BLOCK;
        screen[1022] = SPRITE_BALL_BLOCK;
        screen[1023] = SPRITE_FLAG_BLOCK;
    }

    draw_temp_sample_block();
}

static void init_sprites(void)
{
    copy_sprite(SPRITE_GOLFER_ADDR, sprite_golfer_placeholder);
    copy_sprite(SPRITE_BALL_ADDR, sprite_ball_placeholder);
    copy_sprite(SPRITE_FLAG_ADDR, sprite_flag_placeholder);

    vic.spr_enable = 0;
    vic.spr_msbx = 0;
    vic.spr_multi = 0;
    vic.spr_expand_x = 0;
    vic.spr_expand_y = 0;
    vic.spr_priority = 0;

    vic.spr_color[0] = VCOL_WHITE;
    vic.spr_color[1] = VCOL_YELLOW;
    vic.spr_color[2] = VCOL_LT_GREEN;
    vic.spr_color[3] = VCOL_CYAN;
    vic.spr_color[4] = VCOL_LT_BLUE;
    vic.spr_color[5] = VCOL_LT_RED;
    vic.spr_color[6] = VCOL_WHITE;
    vic.spr_color[7] = VCOL_RED;

    vic.spr_pos[0].x = 88;
    vic.spr_pos[0].y = 126;
    vic.spr_pos[1].x = 112;
    vic.spr_pos[1].y = 126;
    vic.spr_pos[2].x = 88;
    vic.spr_pos[2].y = 147;
    vic.spr_pos[3].x = 112;
    vic.spr_pos[3].y = 147;
    vic.spr_pos[4].x = 88;
    vic.spr_pos[4].y = 168;
    vic.spr_pos[5].x = 112;
    vic.spr_pos[5].y = 168;

    vic.spr_pos[6].x = 172;
    vic.spr_pos[6].y = 116;
    vic.spr_pos[7].x = 8;
    vic.spr_pos[7].y = 98;
    vic.spr_msbx = 0x80;

    vic.spr_enable = 0;
}

static void set_golfer_layout(void)
{
    vic.spr_pos[0].x = 88;
    vic.spr_pos[0].y = 126;
    vic.spr_pos[1].x = 112;
    vic.spr_pos[1].y = 126;
    vic.spr_pos[2].x = 88;
    vic.spr_pos[2].y = 147;
    vic.spr_pos[3].x = 112;
    vic.spr_pos[3].y = 147;
    vic.spr_pos[4].x = 88;
    vic.spr_pos[4].y = 168;
    vic.spr_pos[5].x = 112;
    vic.spr_pos[5].y = 168;
}

static void set_sprite_phase(char phase)
{
    vic.spr_enable = 0;
    vic.spr_msbx = 0;

    switch (phase)
    {
        case PHASE_AIMING:
            vic.spr_pos[6].x = 172;
            vic.spr_pos[6].y = 116;
            vic.spr_pos[7].x = 8;
            vic.spr_pos[7].y = 98;
            vic.spr_msbx = 0x80;
            vic.spr_enable = 0xc0;
            break;

        case PHASE_SWING_PRE:
            set_golfer_layout();
            vic.spr_enable = 0x3f;
            break;

        case PHASE_SWING_POST:
            set_golfer_layout();
            vic.spr_pos[6].x = 184;
            vic.spr_pos[6].y = 120;
            vic.spr_enable = 0x7f;
            break;

        default:
            vic.spr_pos[6].x = 236;
            vic.spr_pos[6].y = 82;
            vic.spr_pos[7].x = 8;
            vic.spr_pos[7].y = 98;
            vic.spr_msbx = 0x80;
            vic.spr_enable = 0xc0;
            break;
    }
}

static void set_golfer_frame(char frame)
{
    switch (frame)
    {
        case 1:
            copy_sprite(SPRITE_GOLFER_ADDR, sprite_golfer_swing_a);
            break;

        case 2:
            copy_sprite(SPRITE_GOLFER_ADDR, sprite_golfer_swing_b);
            break;

        case 3:
            copy_sprite(SPRITE_GOLFER_ADDR, sprite_golfer_swing_c);
            break;

        default:
            copy_sprite(SPRITE_GOLFER_ADDR, sprite_golfer_placeholder);
            break;
    }
}

static void set_ball_frame(char frame)
{
    if (frame & 1)
        copy_sprite(SPRITE_BALL_ADDR, sprite_ball_pulse);
    else
        copy_sprite(SPRITE_BALL_ADDR, sprite_ball_placeholder);
}

static void set_golfer_layout_anim(char anim)
{
    char step_x;
    char step_y;

    switch (anim & 3)
    {
        case 1:
            step_x = 4;
            step_y = 3;
            break;

        case 2:
            step_x = 8;
            step_y = 6;
            break;

        case 3:
            step_x = 4;
            step_y = 3;
            break;

        default:
            step_x = 0;
            step_y = 0;
            break;
    }

    vic.spr_pos[0].x = 88 + step_x;
    vic.spr_pos[0].y = 126 - step_y;
    vic.spr_pos[1].x = 112 + step_x;
    vic.spr_pos[1].y = 126 - step_y;
    vic.spr_pos[2].x = 88 + step_x;
    vic.spr_pos[2].y = 147;
    vic.spr_pos[3].x = 112 + step_x;
    vic.spr_pos[3].y = 147;
    vic.spr_pos[4].x = 88 - step_x;
    vic.spr_pos[4].y = 168;
    vic.spr_pos[5].x = 112 - step_x;
    vic.spr_pos[5].y = 168;
}

static void set_golfer_colors(char anim)
{
    char base = anim & 3;

    vic.spr_color[0] = stripe_colors[(base + 0) & 7];
    vic.spr_color[1] = stripe_colors[(base + 1) & 7];
    vic.spr_color[2] = stripe_colors[(base + 2) & 7];
    vic.spr_color[3] = stripe_colors[(base + 3) & 7];
    vic.spr_color[4] = stripe_colors[(base + 4) & 7];
    vic.spr_color[5] = stripe_colors[(base + 5) & 7];
}

static void apply_sprite_animation(char phase, unsigned frame)
{
    char anim = ((frame >> 3) + phase) & 3;

    if (phase == PHASE_SWING_PRE || phase == PHASE_SWING_POST)
    {
        set_golfer_layout_anim(anim);
        set_golfer_colors(anim);

        if (phase == PHASE_SWING_POST)
        {
            vic.spr_pos[6].x = 180 + ((frame >> 2) & 15);
            vic.spr_pos[6].y = 122 - ((frame >> 3) & 7);
            vic.spr_color[6] = stripe_colors[(anim + 6) & 7];
        }
    }
    else if (phase == PHASE_BALL_FLIGHT)
    {
        set_golfer_layout();
        set_golfer_colors(0);
        vic.spr_pos[6].x = 196 + ((frame >> 1) & 63);
        vic.spr_pos[6].y = 76 + ((frame >> 3) & 15);
        vic.spr_color[6] = stripe_colors[(anim + 6) & 7];
    }
    else
    {
        set_golfer_layout();
        set_golfer_colors(0);
        vic.spr_color[6] = VCOL_WHITE;
    }
}

static void wait_bottom_frame(void)
{
    while (((*(volatile unsigned char *)0xd011) & 0x80) == 0)
    {
    }

    while (((*(volatile unsigned char *)0xd011) & 0x80) != 0)
    {
    }
}

__asm d011_d012sync_d018_stripe_kernel
{
    ldx #$00

kernel_line:
    lda $d012
    and #$07
    ora #$38
    sta $d011

    txa
    and #$07
    asl
    asl
    asl
    asl
    ora #$08
    sta $d018

    txa
    and #$07
    ora #$08
    sta $d020

    lda $d012
wait_next:
    cmp $d012
    beq wait_next

    inx
    cpx #$50
    bne kernel_line

    lda #$08
    sta $d018
    lda #$3b
    sta $d011
    lda #$06
    sta $d020
    rts
}

int main(void)
{
    unsigned frame = 0;

    mmap_trampoline();
    force_1mhz();
    disable_cia_irqs();

    fill_bitmap();
    fill_screen_pages();
    init_sprites();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    vic.memptr = D018_BITMAP_6000;
    vic.ctrl1 = D011_NORMAL;

    mmap_set(MMAP_NO_ROM);
    rirq_init(false);

    rirq_build(&top_irq, 2);
    rirq_write(&top_irq, 0, &vic.color_border, VCOL_BLACK);
    rirq_write(&top_irq, 1, &vic.color_back, VCOL_BLACK);
    rirq_set(0, 48, &top_irq);

    rirq_build(&kernel_irq, 1);
    rirq_call(&kernel_irq, 0, d011_d012sync_d018_stripe_kernel);
    rirq_set(1, 58, &kernel_irq);

    rirq_build(&bottom_irq, 3);
    rirq_write(&bottom_irq, 0, &vic.memptr, D018_BITMAP_6000);
    rirq_write(&bottom_irq, 1, &vic.ctrl1, D011_NORMAL);
    rirq_write(&bottom_irq, 2, &vic.color_border, VCOL_BLUE);
    rirq_set(2, 150, &bottom_irq);

    rirq_build(&final_irq, 0);
    rirq_set(3, 250, &final_irq);

    rirq_sort();
    rirq_start();

    draw_restored_bitmap_rect();
    draw_restored_color_rect();
    stash_bitmap_rect_to_reu();
    stash_color_rect_to_reu();

    draw_bitmap_rect_marker();
    draw_color_marker();

    while (frame < 48)
    {
        wait_bottom_frame();
        ++frame;
    }

    fetch_bitmap_rect_from_reu();
    fetch_color_rect_from_reu();

    while (1)
        wait_bottom_frame();

    return 0;
}
