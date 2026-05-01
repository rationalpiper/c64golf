/*
 * afli_split_slots_probe.c - split D018 and D011 AFLI timing diagnostic
 *
 * Results so far:
 * - direct $D011 rasterirq slots are stable.
 * - sparse, badline-aligned $D018 rasterirq slots are stable.
 * - dense combined $D018+$D011 slots crashed.
 *
 * This probe combines the two again, but keeps them in separate rasterirq
 * slots: $D018 is changed before the selected line, and $D011 y-scroll is
 * changed on the selected line. It uses only eight test lines first.
 *
 * Pass signal:
 *   - program stays on screen
 *   - no crash to READY
 *   - no full-screen flashing, scrolling, or moving upper-left rectangle
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0a00, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>

#define NUM_IRQS 18
#include <c64/rasterirq.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

#define D011_NORMAL (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL | 3)
#define D011_FLI_BASE (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL)
#define D018_BITMAP_6000 0x08

RIRQCode irq_slot[18];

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

static void add_d018_slot(char slot, char raster, char d018, char border)
{
    rirq_build(&irq_slot[slot], 2);
    rirq_write(&irq_slot[slot], 0, &vic.memptr, d018);
    rirq_write(&irq_slot[slot], 1, &vic.color_border, border);
    rirq_set(slot, raster, &irq_slot[slot]);
}

static void add_d011_slot(char slot, char raster, char d011, char border)
{
    rirq_build(&irq_slot[slot], 2);
    rirq_write(&irq_slot[slot], 0, &vic.ctrl1, d011);
    rirq_write(&irq_slot[slot], 1, &vic.color_border, border);
    rirq_set(slot, raster, &irq_slot[slot]);
}

int main(void)
{
    char i;

    mmap_trampoline();
    force_1mhz();
    disable_cia_irqs();

    fill_bitmap();
    fill_screen_pages();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    vic.spr_enable = 0;
    vic.memptr = D018_BITMAP_6000;
    vic.ctrl1 = D011_NORMAL;

    mmap_set(MMAP_NO_ROM);
    rirq_init(false);

    for (i = 0; i < 8; ++i)
    {
        char line = 51 + i * 8;
        char d018 = D018_BITMAP_6000 | (i << 4);
        char d011 = D011_FLI_BASE | (line & 7);

        add_d018_slot(i * 2, line - 1, d018, colors[i]);
        add_d011_slot(i * 2 + 1, line, d011, colors[i]);
    }

    add_d011_slot(16, 116, D011_NORMAL, VCOL_BLUE);
    add_d018_slot(17, 117, D018_BITMAP_6000, VCOL_BLUE);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
