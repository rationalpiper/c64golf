/*
 * reu_test.c — REU DMA Transfer Proof-of-Concept
 *
 * Build:
 *   & "C:\Program Files\oscar64\bin\oscar64.exe" -O2 -o=build\reu_test.prg src\c64\game\reu_test.c
 *
 * Expected visual output on C64U:
 *   - Border color: blue
 *   - Background color: black
 *   - Row 1:  "C64 GOLF - REU TEST" in white text, centered
 *   - Row 3:  "CHECKING REU PRESENCE..." in light grey
 *   - Row 4:  "REU STATUS: $XX" in light grey (raw $DF00 value)
 *   - Row 6:  "REU DETECTED - XX BANKS (XX MB)" in light green
 *             (or "REU NOT DETECTED" in red, then halts)
 *   - Row 8:  "TESTING BANK 0..." in light grey
 *   - Row 9:  "  STASH: 1024 BYTES TO REU BANK 0"
 *   - Row 10: "  CLEAR: C64 RAM ZEROED"
 *   - Row 11: "  FETCH: 1024 BYTES FROM REU BANK 0"
 *   - Row 12: "  BANK 0: 1024 BYTES OK" in light green (or FAIL message in red)
 *   - Row 14: "TESTING BANK 1..." in light grey
 *   - Row 15: "  STASH: 1024 BYTES TO REU BANK 1"
 *   - Row 16: "  CLEAR: C64 RAM ZEROED"
 *   - Row 17: "  FETCH: 1024 BYTES FROM REU BANK 1"
 *   - Row 18: "  BANK 1: 1024 BYTES OK" in light green (or FAIL message in red)
 *   - Row 20: "ALL TESTS PASSED" in light green (or failure summary)
 *   - Row 22: "PRESS ANY KEY..." in cyan
 *   - Waits for keypress, then returns to BASIC
 *
 * Proves: REU is accessible from Oscar64 C via <c64/reu.h>,
 *         REU presence is checked via $DF00 read BEFORE any DMA,
 *         DMA STASH (C64 → REU) and FETCH (REU → C64) work correctly,
 *         1024-byte bulk transfers maintain data integrity,
 *         full 24-bit REU addressing works across banks 0 and 1.
 *
 * REU registers used (via Oscar64's reu struct at $DF00):
 *   $DF00: Status register — read FIRST for REU presence detection
 *          (before any DMA operations). $FF = no REU (open bus).
 *   $DF01: Command register — $90 = STASH (C64→REU), $91 = FETCH (REU→C64)
 *          Oscar64 uses REU_CMD_EXEC|REU_CMD_FF00|REU_CMD_STORE for stash
 *          and REU_CMD_EXEC|REU_CMD_FF00|REU_CMD_LOAD for fetch
 *   $DF02-$DF03: C64 base address (low/high)
 *   $DF04-$DF05: REU base address (low/mid)
 *   $DF06: REU bank number (high byte of 24-bit REU address)
 *   $DF07-$DF08: Transfer length (low/high)
 *   $DF09: Interrupt mask
 *   $DF0A: Address control (increment modes)
 */

#include <c64/vic.h>
#include <c64/reu.h>
#include <conio.h>
#include <string.h>

/* ------------------------------------------------------------------
 * Test data size: 1024 bytes (1KB)
 * ------------------------------------------------------------------ */
#define TEST_SIZE  1024

/* ------------------------------------------------------------------
 * Test buffers in C64 RAM
 * source_buf: holds test pattern data for stash operations
 * fetch_buf:  receives data from fetch operations
 * Using separate buffers to ensure no overlap or aliasing
 * ------------------------------------------------------------------ */
static char source_buf[TEST_SIZE];
static char fetch_buf[TEST_SIZE];

/* ------------------------------------------------------------------
 * REU bank addresses
 * Bank 0: 0x000000 (bank byte $DF06 = 0)
 * Bank 1: 0x010000 (bank byte $DF06 = 1)
 * ------------------------------------------------------------------ */
#define REU_BANK_0_ADDR  0x00000UL
#define REU_BANK_1_ADDR  0x10000UL

/* ------------------------------------------------------------------
 * Number-to-string conversion buffer
 * ------------------------------------------------------------------ */
static char num_buf[12];

static char * uint_to_str(unsigned int val)
{
    char i = 11;
    num_buf[11] = 0;

    if (val == 0)
    {
        num_buf[10] = '0';
        return &num_buf[10];
    }

    while (val > 0 && i > 0)
    {
        i--;
        num_buf[i] = '0' + (char)(val % 10);
        val /= 10;
    }

    return &num_buf[i];
}

/* ------------------------------------------------------------------
 * Helper: print a string at a given screen position
 * ------------------------------------------------------------------ */
static void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s)
    {
        putch(*s);
        s++;
    }
}

/* ------------------------------------------------------------------
 * Fill source buffer with incrementing byte pattern
 * Pattern: 0x00, 0x01, ..., 0xFF, 0x00, 0x01, ..., 0xFF
 * (256-byte pattern repeated 4 times = 1024 bytes)
 * ------------------------------------------------------------------ */
static void fill_test_pattern(void)
{
    unsigned int i;
    for (i = 0; i < TEST_SIZE; i++)
    {
        source_buf[i] = (char)(i & 0xFF);
    }
}

/* ------------------------------------------------------------------
 * Clear a buffer to zero
 * ------------------------------------------------------------------ */
static void clear_buffer(char * buf, unsigned int size)
{
    unsigned int i;
    for (i = 0; i < size; i++)
    {
        buf[i] = 0x00;
    }
}

/* ------------------------------------------------------------------
 * Verify fetched data matches expected pattern
 * Returns -1 if all bytes match, or the index of first mismatch
 * ------------------------------------------------------------------ */
static int verify_data(void)
{
    unsigned int i;
    for (i = 0; i < TEST_SIZE; i++)
    {
        char expected = (char)(i & 0xFF);
        if (fetch_buf[i] != expected)
        {
            return (int)i;
        }
    }
    return -1;  /* All bytes match */
}

/* ------------------------------------------------------------------
 * Hex digit lookup for byte-to-hex conversion
 * ------------------------------------------------------------------ */
static const char hex_chars[] = "0123456789ABCDEF";

/* ------------------------------------------------------------------
 * Convert a byte value to a 2-character hex string (e.g., 0x10 → "10")
 * Result is written into a static buffer and returned.
 * ------------------------------------------------------------------ */
static char hex_buf[4];

static char * byte_to_hex(unsigned char val)
{
    hex_buf[0] = '$';
    hex_buf[1] = hex_chars[(val >> 4) & 0x0F];
    hex_buf[2] = hex_chars[val & 0x0F];
    hex_buf[3] = 0;
    return hex_buf;
}

/* ------------------------------------------------------------------
 * Check REU presence by reading the $DF00 status register directly.
 *
 * IMPORTANT: This reads $DF00 via a volatile pointer cast — NO DMA
 * operations are performed. On a system without REU, $DF00 reads as
 * $FF (open bus). On a system with REU, $DF00 returns the status
 * register with version bits in the low nibble.
 *
 * Returns the raw byte value read from $DF00.
 * ------------------------------------------------------------------ */
static unsigned char read_reu_status(void)
{
    return *(volatile unsigned char *)0xDF00;
}

/* ------------------------------------------------------------------
 * Perform a stash/fetch round-trip test on a given REU bank
 *
 * bank_num:  0 or 1 (for display purposes)
 * reu_addr:  base address in REU memory (includes bank in bits 16+)
 * row:       screen row to start displaying results
 *
 * Returns 1 if test passed, 0 if failed
 * ------------------------------------------------------------------ */
static char test_bank(char bank_num, unsigned long reu_addr, char row)
{
    int fail_idx;
    char * str;

    /* Display test header */
    textcolor(COLOR_LT_GREY);
    if (bank_num == 0)
        print_at(1, row, "TESTING BANK 0...");
    else
        print_at(1, row, "TESTING BANK 1...");

    /* Step 1: Fill source buffer with test pattern */
    fill_test_pattern();

    /* Step 2: DMA STASH — transfer test pattern from C64 RAM to REU
     * This writes to the REU registers:
     *   $DF02-$DF03 (laddr) = address of source_buf
     *   $DF04-$DF05 (raddr) = low 16 bits of reu_addr
     *   $DF06 (rbank) = bank number (reu_addr >> 16)
     *   $DF07-$DF08 (length) = TEST_SIZE
     *   $DF0A (ctrl) = increment both addresses
     *   $DF01 (cmd) = execute store (STASH: C64 → REU)
     */
    reu_store(reu_addr, source_buf, TEST_SIZE);

    textcolor(COLOR_MED_GREY);
    print_at(3, row + 1, "STASH: 1024 BYTES TO REU");

    /* Step 3: Clear the C64 RAM buffers to prove fetch works */
    clear_buffer(source_buf, TEST_SIZE);
    clear_buffer(fetch_buf, TEST_SIZE);

    print_at(3, row + 2, "CLEAR: C64 RAM ZEROED");

    /* Step 4: DMA FETCH — transfer data from REU back to C64 RAM
     * This writes to the REU registers:
     *   $DF02-$DF03 (laddr) = address of fetch_buf
     *   $DF04-$DF05 (raddr) = low 16 bits of reu_addr
     *   $DF06 (rbank) = bank number (reu_addr >> 16)
     *   $DF07-$DF08 (length) = TEST_SIZE
     *   $DF0A (ctrl) = increment both addresses
     *   $DF01 (cmd) = execute load (FETCH: REU → C64)
     */
    reu_load(reu_addr, fetch_buf, TEST_SIZE);

    print_at(3, row + 3, "FETCH: 1024 BYTES FROM REU");

    /* Step 5: Byte-by-byte comparison */
    fail_idx = verify_data();

    if (fail_idx == -1)
    {
        /* All bytes match — PASS */
        textcolor(COLOR_LT_GREEN);
        if (bank_num == 0)
            print_at(3, row + 4, "BANK 0: 1024 BYTES OK");
        else
            print_at(3, row + 4, "BANK 1: 1024 BYTES OK");
        return 1;
    }
    else
    {
        /* Mismatch found — FAIL */
        textcolor(COLOR_RED);
        if (bank_num == 0)
            print_at(3, row + 4, "BANK 0: FAIL AT BYTE ");
        else
            print_at(3, row + 4, "BANK 1: FAIL AT BYTE ");
        str = uint_to_str((unsigned int)fail_idx);
        print_at(24, row + 4, str);
        return 0;
    }
}

/* ------------------------------------------------------------------
 * MAIN
 * ------------------------------------------------------------------ */
int main(void)
{
    unsigned char reu_status;
    int reu_pages;
    char bank0_pass, bank1_pass;
    char * str;

    /* ---- Setup screen ---- */
    clrscr();
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;

    /* ---- Title ---- */
    textcolor(COLOR_WHITE);
    print_at(10, 1, "C64 GOLF - REU TEST");

    /* ---- Step 1: Read $DF00 status register BEFORE any DMA ---- */
    textcolor(COLOR_LT_GREY);
    print_at(1, 3, "CHECKING REU PRESENCE...");

    /* Read $DF00 directly via volatile pointer — NO DMA here.
     * On open bus (no REU), $DF00 reads as $FF.
     * On real REU, the status register contains version/status bits. */
    reu_status = read_reu_status();

    /* Display the raw $DF00 value for diagnostic confirmation */
    print_at(1, 4, "REU STATUS: ");
    print_at(13, 4, byte_to_hex(reu_status));

    /* Check for no-REU sentinel: $FF means open bus (no hardware) */
    if (reu_status == 0xFF)
    {
        /* REU not detected — display error and halt.
         * NO DMA operations have been attempted. */
        textcolor(COLOR_RED);
        print_at(1, 6, "REU NOT DETECTED");
        textcolor(COLOR_LT_GREY);
        print_at(1, 8, "STATUS $FF = NO REU (OPEN BUS)");
        print_at(1, 9, "THIS TEST REQUIRES A C64");
        print_at(1, 10, "WITH REU (E.G. C64 ULTIMATE)");

        textcolor(COLOR_CYAN);
        print_at(12, 22, "PRESS ANY KEY...");
        getch();
        return 1;
    }

    /* ---- Step 2: REU present — now safe to use DMA operations ---- */
    /* Count REU banks using reu_count_pages() (uses DMA internally) */
    reu_pages = reu_count_pages();

    if (reu_pages == 0)
    {
        /* $DF00 indicated REU present but page count returned 0.
         * This shouldn't happen, but handle it gracefully. */
        textcolor(COLOR_RED);
        print_at(1, 6, "REU ERROR: STATUS OK BUT 0 BANKS");
        textcolor(COLOR_LT_GREY);
        print_at(1, 8, "STATUS REGISTER WAS ");
        print_at(21, 8, byte_to_hex(reu_status));
        print_at(1, 9, "BUT DMA PAGE COUNT RETURNED 0");

        textcolor(COLOR_CYAN);
        print_at(12, 22, "PRESS ANY KEY...");
        getch();
        return 1;
    }

    /* REU detected — show bank count and size */
    textcolor(COLOR_LT_GREEN);
    print_at(1, 6, "REU DETECTED - ");
    str = uint_to_str((unsigned int)reu_pages);
    print_at(16, 6, str);
    print_at(16 + (char)strlen(str), 6, " BANKS");

    /* Show size in KB or MB */
    textcolor(COLOR_LT_GREY);
    if (reu_pages >= 16)
    {
        /* Show as MB (pages * 64KB / 1024 = pages / 16 MB) */
        str = uint_to_str((unsigned int)(reu_pages >> 4));
        print_at(1, 7, "(");
        print_at(2, 7, str);
        print_at(2 + (char)strlen(str), 7, " MB)");
    }
    else
    {
        /* Show as KB (pages * 64) */
        str = uint_to_str((unsigned int)(reu_pages * 64));
        print_at(1, 7, "(");
        print_at(2, 7, str);
        print_at(2 + (char)strlen(str), 7, " KB)");
    }

    /* ---- Step 3: Test Bank 0 ---- */
    bank0_pass = test_bank(0, REU_BANK_0_ADDR, 9);

    /* ---- Step 4: Test Bank 1 ---- */
    bank1_pass = test_bank(1, REU_BANK_1_ADDR, 15);

    /* ---- Summary ---- */
    if (bank0_pass && bank1_pass)
    {
        textcolor(COLOR_LT_GREEN);
        print_at(12, 20, "ALL TESTS PASSED");
    }
    else
    {
        textcolor(COLOR_RED);
        if (!bank0_pass && !bank1_pass)
            print_at(10, 20, "BOTH BANKS FAILED");
        else if (!bank0_pass)
            print_at(10, 20, "BANK 0 FAILED");
        else
            print_at(10, 20, "BANK 1 FAILED");
    }

    /* ---- Prompt ---- */
    textcolor(COLOR_CYAN);
    print_at(12, 22, "PRESS ANY KEY...");
    getch();

    return 0;
}
