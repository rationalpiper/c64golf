/*
 * afli_left_edge_probe.c - AFLI left-edge artifact characterization probe
 *
 * Gate 2 follow-up from afli_8bank_stripe_probe.c:
 * - Keep D012-derived D011 y-scroll timing.
 * - Keep compact D018 page switching across the 8 AFLI screen RAM banks.
 * - Change only synthetic bitmap/screen-page data to mark the FLI bug zone.
 *
 * Build with -dNUM_IRQS=4.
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

        /*
         * Left-edge markers:
         *   col 0..5 mark content pixels 0,8,16,24,32,40.
         *   col 8,12,16,20 are known-safe comparison markers.
         * Other zones retain mixed solid/pattern content so the screen-bank
         * colors still prove useful AFLI-like per-strip variation.
         */
        if (col < 6)
            byte = 0x80;
        else if (col == 8 || col == 12 || col == 16 || col == 20)
            byte = 0xf0;
        else if (col < 12)
            byte = 0x00;
        else if (col < 20)
            byte = 0xaa;
        else if (col < 28)
            byte = 0x55;
        else if (col < 36)
            byte = (col & 1) ? 0xcc : 0x33;
        else
            byte = (col & 1) ? 0xf0 : 0x0f;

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

        for (i = 0; i < 1000; ++i)
        {
            char col = i % 40;
            char row = i / 40;
            char fg = stripe_colors[(page + row) & 7];
            char bg = stripe_colors[(page + row + 4 + (col >> 3)) & 7];

            if (col < 6)
            {
                bg = VCOL_BLACK;
                fg = stripe_colors[(page + col) & 7];
            }
            else if (col == 8 || col == 12 || col == 16 || col == 20)
            {
                bg = VCOL_BLACK;
                fg = stripe_colors[(page + row + col) & 7];
            }

            screen[i] = (fg << 4) | bg;
        }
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

    while (1)
    {
    }

    return 0;
}
