/*
 * afli_d011_phase_color_rows_probe.c - character-row phase map diagnostic
 *
 * The separated phase-block probe produced only small black bars, but the
 * phase identity was still hard to read. This variant aligns each 8-line
 * phase test to alternating character rows and colors the bitmap attribute
 * rows themselves. From top to bottom, colored rows represent phases 0..7.
 *
 * Phase row colors:
 * 0 red, 1 green, 2 cyan, 3 yellow, 4 white, 5 purple, 6 light red, 7 light green.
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

static const char phase_colors[8] = {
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

        if (col < 5 || col >= 35)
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

static char color_for_row(char row)
{
    if (row >= 1 && row <= 15 && (row & 1))
        return phase_colors[row >> 1];
    return VCOL_WHITE;
}

static void fill_screen(void)
{
    char row, col;
    for (row = 0; row < 25; ++row)
    {
        char fg = color_for_row(row);
        char value = (fg << 4) | VCOL_BLACK;
        for (col = 0; col < 40; ++col)
            SCREEN_BASE[row * 40 + col] = value;
    }
}

__asm d011_phase_color_rows_kernel
{
    ldx #$00

phase0_line:
    lda #$02
    sta $d020
    txa
    clc
    adc #$00
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase0_wait:
    cmp $d012
    beq phase0_wait
    inx
    cpx #$08
    bne phase0_line

    ldy #$08
gap0:
    lda #$3b
    sta $d011
    lda $d012
gap0_wait:
    cmp $d012
    beq gap0_wait
    dey
    bne gap0

    ldx #$00
phase1_line:
    lda #$05
    sta $d020
    txa
    clc
    adc #$01
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase1_wait:
    cmp $d012
    beq phase1_wait
    inx
    cpx #$08
    bne phase1_line

    ldy #$08
gap1:
    lda #$3b
    sta $d011
    lda $d012
gap1_wait:
    cmp $d012
    beq gap1_wait
    dey
    bne gap1

    ldx #$00
phase2_line:
    lda #$03
    sta $d020
    txa
    clc
    adc #$02
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase2_wait:
    cmp $d012
    beq phase2_wait
    inx
    cpx #$08
    bne phase2_line

    ldy #$08
gap2:
    lda #$3b
    sta $d011
    lda $d012
gap2_wait:
    cmp $d012
    beq gap2_wait
    dey
    bne gap2

    ldx #$00
phase3_line:
    lda #$07
    sta $d020
    txa
    clc
    adc #$03
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase3_wait:
    cmp $d012
    beq phase3_wait
    inx
    cpx #$08
    bne phase3_line

    ldy #$08
gap3:
    lda #$3b
    sta $d011
    lda $d012
gap3_wait:
    cmp $d012
    beq gap3_wait
    dey
    bne gap3

    ldx #$00
phase4_line:
    lda #$01
    sta $d020
    txa
    clc
    adc #$04
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase4_wait:
    cmp $d012
    beq phase4_wait
    inx
    cpx #$08
    bne phase4_line

    ldy #$08
gap4:
    lda #$3b
    sta $d011
    lda $d012
gap4_wait:
    cmp $d012
    beq gap4_wait
    dey
    bne gap4

    ldx #$00
phase5_line:
    lda #$04
    sta $d020
    txa
    clc
    adc #$05
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase5_wait:
    cmp $d012
    beq phase5_wait
    inx
    cpx #$08
    bne phase5_line

    ldy #$08
gap5:
    lda #$3b
    sta $d011
    lda $d012
gap5_wait:
    cmp $d012
    beq gap5_wait
    dey
    bne gap5

    ldx #$00
phase6_line:
    lda #$0a
    sta $d020
    txa
    clc
    adc #$06
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase6_wait:
    cmp $d012
    beq phase6_wait
    inx
    cpx #$08
    bne phase6_line

    ldy #$08
gap6:
    lda #$3b
    sta $d011
    lda $d012
gap6_wait:
    cmp $d012
    beq gap6_wait
    dey
    bne gap6

    ldx #$00
phase7_line:
    lda #$0d
    sta $d020
    txa
    clc
    adc #$07
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase7_wait:
    cmp $d012
    beq phase7_wait
    inx
    cpx #$08
    bne phase7_line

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
    rirq_call(&kernel_irq, 0, d011_phase_color_rows_kernel);
    rirq_set(1, 58, &kernel_irq);

    rirq_build(&bottom_irq, 3);
    rirq_write(&bottom_irq, 0, &vic.memptr, D018_BITMAP_6000);
    rirq_write(&bottom_irq, 1, &vic.ctrl1, D011_NORMAL);
    rirq_write(&bottom_irq, 2, &vic.color_border, VCOL_BLUE);
    rirq_set(2, 186, &bottom_irq);

    rirq_build(&final_irq, 0);
    rirq_set(3, 250, &final_irq);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
