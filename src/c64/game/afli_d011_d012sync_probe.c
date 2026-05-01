/*
 * afli_d011_d012sync_probe.c - self-synchronizing D011 diagnostic
 *
 * The phase sweep probes showed stable, tiny black bars, but mapping those
 * bars to a fixed loop-counter phase remained ambiguous. This probe removes
 * the loop-counter phase entirely: each forced-FLI line writes D011 from the
 * actual current raster low bits, `($d012 & 7) | $38`.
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

static const char row_colors[8] = {
    VCOL_RED, VCOL_GREEN, VCOL_CYAN, VCOL_YELLOW,
    VCOL_WHITE, VCOL_PURPLE, VCOL_LT_RED, VCOL_LT_GREEN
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

        if (col < 4 || col >= 36)
            byte = 0xff;
        else if (col == 8 || col == 16 || col == 24 || col == 32)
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
    char row, col;

    for (row = 0; row < 25; ++row)
    {
        char fg = row_colors[row & 7];
        char value = (fg << 4) | VCOL_BLACK;
        for (col = 0; col < 40; ++col)
            SCREEN_BASE[row * 40 + col] = value;
    }
}

__asm d011_d012sync_kernel
{
    ldx #$00

kernel_line:
    lda $d012
    and #$07
    ora #$38
    sta $d011

    lda $d012
wait_next:
    cmp $d012
    beq wait_next

    inx
    cpx #$50
    bne kernel_line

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
    fill_screen();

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
    rirq_call(&kernel_irq, 0, d011_d012sync_kernel);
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
