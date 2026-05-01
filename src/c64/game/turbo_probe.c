/*
 * turbo_probe.c - text-mode Ultimate 64 turbo isolation test
 *
 * This deliberately avoids bitmap mode and polygon rendering. It answers
 * one question: can software control turbo through $D031 on this machine?
 */

#include <c64/vic.h>
#include <conio.h>
#include <string.h>

#define TURBO_REG (*(volatile unsigned char *)0xd031)

static volatile unsigned int sink;
static char num_buf[12];

static void print_at(char x, char y, const char *s)
{
    gotoxy(x, y);
    while (*s)
        putch(*s++);
}

static void print_hex_byte(unsigned char v)
{
    static const char hex[] = "0123456789ABCDEF";
    putch('$');
    putch(hex[(v >> 4) & 15]);
    putch(hex[v & 15]);
}

static char *ulong_to_str(unsigned long val)
{
    char i = 11;
    num_buf[11] = 0;

    if (val == 0) {
        num_buf[10] = '0';
        return &num_buf[10];
    }

    while (val > 0 && i > 0) {
        i--;
        num_buf[i] = '0' + (char)(val % 10);
        val /= 10;
    }

    return &num_buf[i];
}

static void cpu_work_chunk(void)
{
    unsigned char i;

    i = 0;
    do {
        sink += (unsigned int)i;
        sink ^= (unsigned int)(i << 1);
        ++i;
    } while (i != 0);
}

static void wait_next_frame_edge(void)
{
    while (vic.ctrl1 & VIC_CTRL1_RST8)
        ;
    while (!(vic.ctrl1 & VIC_CTRL1_RST8))
        ;
}

static unsigned long bench_for_frames(unsigned char frames)
{
    unsigned long chunks = 0;
    unsigned char last_high;
    unsigned char now_high;

    wait_next_frame_edge();
    last_high = vic.ctrl1 & VIC_CTRL1_RST8;

    while (frames > 0) {
        cpu_work_chunk();
        chunks++;

        now_high = vic.ctrl1 & VIC_CTRL1_RST8;
        if (now_high && !last_high)
            frames--;
        last_high = now_high;
    }

    return chunks;
}

int main(void)
{
    unsigned char d031_initial;
    unsigned char d031_after_0;
    unsigned char d031_after_15;
    unsigned long normal_chunks;
    unsigned long turbo_chunks;
    unsigned long ratio;
    char *s;

    TURBO_REG = 0;
    d031_initial = TURBO_REG;

    clrscr();
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;

    textcolor(COLOR_WHITE);
    print_at(7, 1, "C64 GOLF - TURBO PROBE");

    textcolor(COLOR_LT_GREY);
    print_at(2, 3, "THIS TEST IS TEXT ONLY.");
    print_at(2, 4, "IF D031 READS $FF, ENABLE:");
    print_at(2, 5, "TURBO CONTROL: U64 REGISTERS");

    textcolor(COLOR_CYAN);
    print_at(2, 7, "INITIAL D031: ");
    print_hex_byte(d031_initial);

    TURBO_REG = 0;
    d031_after_0 = TURBO_REG;
    print_at(2, 8, "AFTER WRITE 0: ");
    print_hex_byte(d031_after_0);

    TURBO_REG = 15;
    d031_after_15 = TURBO_REG;
    TURBO_REG = 0;
    print_at(2, 9, "AFTER WRITE 15:");
    print_hex_byte(d031_after_15);

    textcolor(COLOR_YELLOW);
    print_at(2, 11, "PRESS KEY FOR 1MHZ BENCH");
    getch();

    TURBO_REG = 0;
    normal_chunks = bench_for_frames(50);

    textcolor(COLOR_YELLOW);
    print_at(2, 13, "PRESS KEY FOR TURBO BENCH");
    getch();

    TURBO_REG = 15;
    turbo_chunks = bench_for_frames(50);
    TURBO_REG = 0;

    clrscr();
    textcolor(COLOR_WHITE);
    print_at(7, 1, "C64 GOLF - TURBO PROBE");

    textcolor(COLOR_CYAN);
    print_at(2, 4, "1MHZ CHUNKS:  ");
    s = ulong_to_str(normal_chunks);
    print_at(16, 4, s);

    print_at(2, 6, "TURBO CHUNKS: ");
    s = ulong_to_str(turbo_chunks);
    print_at(16, 6, s);

    textcolor(COLOR_YELLOW);
    if (normal_chunks > 0) {
        ratio = turbo_chunks / normal_chunks;
        print_at(2, 8, "RATIO: ");
        s = ulong_to_str(ratio);
        print_at(9, 8, s);
        print_at(9 + (char)strlen(s), 8, "X");
    }

    textcolor(COLOR_LT_GREY);
    print_at(2, 11, "D031 0/15 READBACK:");
    gotoxy(22, 11);
    print_hex_byte(d031_after_0);
    putch(' ');
    print_hex_byte(d031_after_15);

    if (d031_after_15 == 0xff) {
        textcolor(COLOR_RED);
        print_at(2, 14, "D031 UNAVAILABLE: CHECK U64 MENU");
    } else if (turbo_chunks > normal_chunks * 5UL) {
        textcolor(COLOR_LT_GREEN);
        print_at(13, 14, "*** PASS ***");
    } else {
        textcolor(COLOR_RED);
        print_at(2, 14, "NO TURBO SPEEDUP DETECTED");
    }

    textcolor(COLOR_CYAN);
    print_at(12, 22, "PRESS ANY KEY...");
    getch();

    return 0;
}
