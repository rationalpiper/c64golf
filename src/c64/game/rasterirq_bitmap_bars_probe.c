/*
 * rasterirq_bitmap_bars_probe.c - raster IRQ sanity check in hires bitmap mode
 *
 * This deliberately does NOT attempt FLI. It keeps a normal hires bitmap
 * screen visible at $4000/$6000 and uses Oscar64's rasterirq library only to
 * change border/background colors at a few raster positions.
 *
 * Expected result:
 *   - stable screen, no fast flashing
 *   - black vertical divider columns from the bitmap pattern
 *   - stable horizontal border/background color bands
 *
 * If this flashes, debug IRQ setup first. If this is stable, the remaining
 * AFLI blocker is specifically the per-line $D011/$D018 FLI cadence.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0a00, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>

#define NUM_IRQS 8
#include <c64/rasterirq.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

RIRQCode band_irq[8];

static void force_1mhz(void)
{
    *(volatile char *)0xd031 = 0;
}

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

static void fill_screen(void)
{
    int i;
    char color = (VCOL_WHITE << 4) | VCOL_BLACK;

    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = color;
}

static void add_band(char slot, char raster, char border, char background)
{
    rirq_build(&band_irq[slot], 3);
    rirq_write(&band_irq[slot], 0, &vic.color_border, border);
    rirq_write(&band_irq[slot], 1, &vic.color_back, background);
    rirq_write(&band_irq[slot], 2, &vic.memptr, 0x08);
    rirq_set(slot, raster, &band_irq[slot]);
}

int main(void)
{
    mmap_trampoline();
    force_1mhz();

    fill_bitmap();
    fill_screen();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    vic.spr_enable = 0;
    vic.memptr = 0x08;

    rirq_init(true);

    add_band(0, 40, VCOL_DARK_GREY, VCOL_BLACK);
    add_band(1, 64, VCOL_RED, VCOL_BLACK);
    add_band(2, 88, VCOL_GREEN, VCOL_BLACK);
    add_band(3, 112, VCOL_BLUE, VCOL_BLACK);
    add_band(4, 136, VCOL_PURPLE, VCOL_BLACK);
    add_band(5, 160, VCOL_ORANGE, VCOL_BLACK);
    add_band(6, 184, VCOL_CYAN, VCOL_BLACK);
    add_band(7, 238, VCOL_BLACK, VCOL_BLACK);

    rirq_sort();
    rirq_start();

    while (1)
    {
        rirq_wait();
    }

    return 0;
}
