/*
 * hello_test.c — Minimal Oscar64 toolchain validation
 *
 * Build:
 *   & "C:\Program Files\oscar64\bin\oscar64.exe" -O2 -o=build\hello_test.prg src\c64\game\hello_test.c
 *
 * Expected visual output on C64U:
 *   - Border color: blue (VCOL_BLUE / 6)
 *   - Background color: black (VCOL_BLACK / 0)
 *   - Screen cleared to black
 *   - Row 10: "C64 GOLF - HELLO TEST" in white text, centered
 *   - Row 12: "TOOLCHAIN OK" in light green text, centered
 *   - Row 16: "OSCAR64 V1.32.271" in light grey text, centered
 *   - Row 18: "PRESS ANY KEY..." in cyan text, centered
 *   - Waits for keypress, then returns to BASIC
 *
 * Proves: Oscar64 C compiler produces working .prg,
 *         VIC-II register access works via <c64/vic.h>,
 *         conio.h text output functions work correctly.
 */

#include <c64/vic.h>
#include <conio.h>

/* Helper: write a PETSCII string at cursor using putch */
void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s)
    {
        putch(*s);
        s++;
    }
}

int main(void)
{
    /* Set VIC-II border to blue and background to black */
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;

    /* Clear screen (fills with spaces in current bg color) */
    clrscr();

    /* Title text — white, centered on row 10 (40 - 21) / 2 = 9 */
    textcolor(COLOR_WHITE);
    print_at(9, 10, "C64 GOLF - HELLO TEST");

    /* Status text — light green, centered on row 12 (40 - 12) / 2 = 14 */
    textcolor(COLOR_LT_GREEN);
    print_at(14, 12, "TOOLCHAIN OK");

    /* Version info — light grey, centered on row 16 (40 - 17) / 2 = 11 */
    textcolor(COLOR_LT_GREY);
    print_at(11, 16, "OSCAR64 V1.32.271");

    /* Prompt — cyan, centered on row 18 (40 - 16) / 2 = 12 */
    textcolor(COLOR_CYAN);
    print_at(12, 18, "PRESS ANY KEY...");

    /* Wait for keypress */
    getch();

    return 0;
}
