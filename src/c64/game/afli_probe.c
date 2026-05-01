/*
 * afli_probe.c - synthetic AFLI/FLI display proof
 *
 * This is intentionally not an image-converter test. It generates an 8-screen
 * hires FLI/AFLI diagnostic pattern directly in RAM:
 *
 *   screen pages: $4000, $4400, ..., $5c00
 *   bitmap:       $6000
 *   VIC bank:     bank 1 ($4000-$7fff)
 *
 * Expected result if FLI/AFLI timing works:
 *   - thin one-pixel horizontal color stripes repeating every 8 lines
 *   - black vertical divider columns
 *
 * If it falls back toward ordinary hires bitmap behavior, the colors will look
 * like thicker 8-pixel bands or mostly a single color.
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <c64/cia.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

#define FLI_START 48
#define FLI_LINES 200

#define D011_BASE (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL)
#define D018_BITMAP_6000 0x08

static const char colors[8] = {
    VCOL_WHITE,
    VCOL_YELLOW,
    VCOL_LT_GREEN,
    VCOL_CYAN,
    VCOL_LT_BLUE,
    VCOL_PURPLE,
    VCOL_LT_RED,
    VCOL_ORANGE
};

static void fill_bitmap(void)
{
    char * bm = BITMAP_BASE;
    int cell;
    char row;

    for (cell = 0; cell < 1000; ++cell)
    {
        char col = cell % 40;
        char byte;

        if (col < 3 || col == 8 || col == 16 || col == 24 || col == 32)
            byte = 0x00;
        else if (col & 1)
            byte = 0xff;
        else
            byte = 0xaa;

        for (row = 0; row < 8; ++row)
            bm[cell * 8 + row] = byte;
    }
}

static void fill_screen_pages(void)
{
    char page;
    int i;

    for (page = 0; page < 8; ++page)
    {
        char * screen = (char *)(0x4000 + ((unsigned)page << 10));
        char color = (colors[page] << 4) | VCOL_BLACK;

        for (i = 0; i < 1000; ++i)
            screen[i] = color;
    }
}

static void afli_display_loop(void)
{
    int line;

    __asm {
        sei
    }

    while (1)
    {
        vic_waitLine(0);

        for (line = 0; line < FLI_LINES; ++line)
        {
            int raster = FLI_START + line;
            char bank = line & 7;

            vic_waitLine(raster);
            vic.memptr = D018_BITMAP_6000 | (bank << 4);
            vic.ctrl1 = D011_BASE | (raster & 7);
        }

        vic.memptr = D018_BITMAP_6000;
        vic.ctrl1 = D011_BASE | 3;
    }
}

int main(void)
{
    mmap_trampoline();

    fill_bitmap();
    fill_screen_pages();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;

    afli_display_loop();

    return 0;
}
