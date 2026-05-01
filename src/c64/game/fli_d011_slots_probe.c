/*
 * fli_d011_slots_probe.c - direct rasterirq $D011 slot diagnostic
 *
 * The previous D011-only probe still waited for an exact raster line from
 * inside the IRQ callout. If that wait misses, it can stall inside the ISR for
 * almost a full frame. This probe removes that pattern completely: every D011
 * write is a normal Oscar64 rasterirq slot.
 *
 * This is not a final AFLI routine. It asks one narrow question:
 *   Can closely-spaced, scheduler-driven $D011 writes stay visually stable
 *   without full-screen flashing or a moving upper-left rectangle?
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
#define D018_BITMAP_6000 0x08

RIRQCode d011_irq[18];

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

static void fill_screen(void)
{
    char y;
    char x;

    for (y = 0; y < 25; ++y)
    {
        char color = (colors[y & 7] << 4) | VCOL_BLACK;
        for (x = 0; x < 40; ++x)
            SCREEN_BASE[(int)y * 40 + x] = color;
    }
}

static void add_d011_slot(char slot, char raster, char d011, char border)
{
    rirq_build(&d011_irq[slot], 2);
    rirq_write(&d011_irq[slot], 0, &vic.ctrl1, d011);
    rirq_write(&d011_irq[slot], 1, &vic.color_border, border);
    rirq_set(slot, raster, &d011_irq[slot]);
}

int main(void)
{
    char i;

    mmap_trampoline();
    force_1mhz();
    disable_cia_irqs();

    fill_bitmap();
    fill_screen();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    vic.spr_enable = 0;
    vic.memptr = D018_BITMAP_6000;
    vic.ctrl1 = D011_NORMAL;

    mmap_set(MMAP_NO_ROM);
    rirq_init(false);

    add_d011_slot(0, 40, D011_NORMAL, VCOL_DARK_GREY);

    for (i = 0; i < 16; ++i)
    {
        char d011 = (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL) | (i & 7);
        add_d011_slot(i + 1, 63 + i, d011, colors[i & 7]);
    }

    add_d011_slot(17, 112, D011_NORMAL, VCOL_BLUE);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
