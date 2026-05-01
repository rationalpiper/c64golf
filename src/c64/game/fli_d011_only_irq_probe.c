/*
 * fli_d011_only_irq_probe.c - short FLI badline forcing diagnostic
 *
 * This removes AFLI screen-page switching from the equation. It uses one
 * screen page at $4000 and one bitmap at $6000, then forces FLI badlines for
 * only 40 rasters by changing $D011 y-scroll. It also uses Oscar64's
 * non-KERNAL raster IRQ path with CIA IRQs disabled, because FLI needs tighter
 * timing than ordinary color-bar raster IRQs.
 *
 * Expected result:
 *   - stable display, no full-screen flashing
 *   - ordinary hires pattern outside the upper-middle test window
 *   - inside the window, the left FLI bug region may shimmer/black out, but
 *     the disturbance should stay locked in place rather than scroll
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0a00, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>

#define NUM_IRQS 4
#include <c64/rasterirq.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

#define D011_NORMAL (VIC_CTRL1_BMM | VIC_CTRL1_DEN | VIC_CTRL1_RSEL | 3)
#define D018_BITMAP_6000 0x08

RIRQCode top_irq, fli_irq, bottom_irq, final_irq;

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

__asm fli_d011_window_40
{
wait_preline:
    lda $d012
    cmp #$3f
    bne wait_preline

    ldx #$00

setup_next_line:
    txa
    and #$07
    ora #$38
    sta $d011

    txa
    clc
    adc #$40
    tay

wait_line:
    cpy $d012
    bne wait_line

    inx
    cpx #$28
    bne setup_next_line

    lda #$3b
    sta $d011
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
    rirq_write(&top_irq, 0, &vic.color_border, VCOL_DARK_GREY);
    rirq_write(&top_irq, 1, &vic.color_back, VCOL_BLACK);
    rirq_set(0, 40, &top_irq);

    rirq_build(&fli_irq, 1);
    rirq_call(&fli_irq, 0, fli_d011_window_40);
    rirq_set(1, 60, &fli_irq);

    rirq_build(&bottom_irq, 3);
    rirq_write(&bottom_irq, 0, &vic.memptr, D018_BITMAP_6000);
    rirq_write(&bottom_irq, 1, &vic.ctrl1, D011_NORMAL);
    rirq_write(&bottom_irq, 2, &vic.color_border, VCOL_BLUE);
    rirq_set(2, 110, &bottom_irq);

    rirq_build(&final_irq, 0);
    rirq_set(3, 250, &final_irq);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
