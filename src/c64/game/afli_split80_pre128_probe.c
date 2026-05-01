/*
 * afli_split80_pre128_probe.c - 80-line split-slot AFLI timing diagnostic
 *
 * Repeats the 80-line/162-slot stress test, but moves the whole window
 * upward so every scheduled raster row remains below 128. Oscar64's rasterirq
 * scheduler writes only $D012 and clears $D011 bit 7, so this isolates the
 * raster-high-bit boundary from the slot-count question.
 *
 * Build this with -dNUM_IRQS=164. The probe uses 162 slots, but Oscar64's
 * rasterirq sort path is safer with NUM_IRQS divisible by four.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0a00, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>

#include <c64/rasterirq.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

#define D011_NORMAL (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL | 3)
#define D011_FLI_BASE (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL)
#define D018_BITMAP_6000 0x08
#define FIRST_LINE 43

RIRQCode irq_slot[162];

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

    for (i = 0; i < 80; ++i)
    {
        char line = FIRST_LINE + i;
        char bank = i & 7;
        char d018 = D018_BITMAP_6000 | (bank << 4);
        char d011 = D011_FLI_BASE | (line & 7);

        add_d018_slot(i * 2, line - 1, d018, colors[bank]);
        add_d011_slot(i * 2 + 1, line, d011, colors[bank]);
    }

    add_d011_slot(160, 126, D011_NORMAL, VCOL_BLUE);
    add_d018_slot(161, 127, D018_BITMAP_6000, VCOL_BLUE);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
