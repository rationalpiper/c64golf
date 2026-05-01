/*
 * afli_d011_phase_sweep_probe.c - compact D011 phase sweep diagnostic
 *
 * The single-phase compact D011 probes are stable but still produce a black
 * rectangle/bar. This probe tests all eight y-scroll phase offsets in one
 * run, using eight 8-line bands. Each band changes the border color so the
 * visible result can be mapped back to phase 0..7.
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
    int i;
    for (i = 0; i < 1000; ++i)
        SCREEN_BASE[i] = (VCOL_WHITE << 4) | VCOL_BLACK;
}

__asm d011_phase_sweep_kernel
{
    ldy #$00

phase0_line:
    lda #$02
    sta $d020
    tya
    clc
    adc #$00
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase0_wait:
    cmp $d012
    beq phase0_wait
    iny
    cpy #$08
    bne phase0_line

    ldy #$00
phase1_line:
    lda #$05
    sta $d020
    tya
    clc
    adc #$01
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase1_wait:
    cmp $d012
    beq phase1_wait
    iny
    cpy #$08
    bne phase1_line

    ldy #$00
phase2_line:
    lda #$03
    sta $d020
    tya
    clc
    adc #$02
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase2_wait:
    cmp $d012
    beq phase2_wait
    iny
    cpy #$08
    bne phase2_line

    ldy #$00
phase3_line:
    lda #$07
    sta $d020
    tya
    clc
    adc #$03
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase3_wait:
    cmp $d012
    beq phase3_wait
    iny
    cpy #$08
    bne phase3_line

    ldy #$00
phase4_line:
    lda #$01
    sta $d020
    tya
    clc
    adc #$04
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase4_wait:
    cmp $d012
    beq phase4_wait
    iny
    cpy #$08
    bne phase4_line

    ldy #$00
phase5_line:
    lda #$04
    sta $d020
    tya
    clc
    adc #$05
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase5_wait:
    cmp $d012
    beq phase5_wait
    iny
    cpy #$08
    bne phase5_line

    ldy #$00
phase6_line:
    lda #$0a
    sta $d020
    tya
    clc
    adc #$06
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase6_wait:
    cmp $d012
    beq phase6_wait
    iny
    cpy #$08
    bne phase6_line

    ldy #$00
phase7_line:
    lda #$0d
    sta $d020
    tya
    clc
    adc #$07
    and #$07
    ora #$38
    sta $d011
    lda $d012
phase7_wait:
    cmp $d012
    beq phase7_wait
    iny
    cpy #$08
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
    rirq_call(&kernel_irq, 0, d011_phase_sweep_kernel);
    rirq_set(1, 50, &kernel_irq);

    rirq_build(&bottom_irq, 3);
    rirq_write(&bottom_irq, 0, &vic.memptr, D018_BITMAP_6000);
    rirq_write(&bottom_irq, 1, &vic.ctrl1, D011_NORMAL);
    rirq_write(&bottom_irq, 2, &vic.color_border, VCOL_BLUE);
    rirq_set(2, 122, &bottom_irq);

    rirq_build(&final_irq, 0);
    rirq_set(3, 250, &final_irq);

    rirq_sort();
    rirq_start();

    while (1)
    {
    }

    return 0;
}
