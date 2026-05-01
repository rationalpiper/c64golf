/*
 * afli_probe_asm.c - synthetic AFLI/FLI display proof with asm timing
 *
 * Same generated display memory as afli_probe.c, but the visible display loop
 * is cycle-aware 6502 assembly. It prepares each FLI line from the previous
 * raster line, after the current line's badline decision should have happened.
 *
 * Expected result:
 *   - thin one-pixel horizontal color stripes repeating every 8 lines
 *   - black vertical divider columns, including the leftmost 24px strip
 *
 * Failure modes worth reporting:
 *   - thick scrolling horizontal line: FLI timing still not locked
 *   - stable thick 8-pixel color bands: ordinary hires color behavior
 *   - blank/frozen display: memory bank or raster setup regression
 */

#include <c64/vic.h>
#include <c64/memmap.h>
#include <c64/cia.h>

#define SCREEN_BASE ((char *)0x4000)
#define BITMAP_BASE ((char *)0x6000)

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

static void afli_display_loop_asm(void)
{
    __asm
    {
        sei

        lda #$7f
        sta $dc0d
        sta $dd0d
        lda $dc0d
        lda $dd0d
        asl $d019

    afli_frame:
        lda #$08
        sta $d018
        lda #$3b
        sta $d011

    wait_bottom:
        lda $d012
        cmp #$fa
        bne wait_bottom

    wait_preline:
        lda $d012
        cmp #$2f
        bne wait_preline

        ldx #$00

    setup_line:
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
        ora #$38
        sta $d011

        txa
        clc
        adc #$30
        tay

    wait_visible_line:
        cpy $d012
        bne wait_visible_line

        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop
        nop

        inx
        cpx #$c8
        bne setup_line

        jmp afli_frame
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
    vic.spr_enable = 0;

    afli_display_loop_asm();

    return 0;
}
