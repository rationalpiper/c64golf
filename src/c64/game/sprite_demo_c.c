/*
 * C64 Sprite Demo - Oscar64 C
 * For C64 Ultimate
 * 
 * Build: oscar64 -O2 -o sprite_demo_c.prg sprite_demo_c.c
 * Or use: c64-pipeline sprite_demo_c.c
 */

#include <c64/vic.h>
#include <c64/joystick.h>
#include <c64/memmap.h>
#include <string.h>

// Sprite data location (must be aligned to 64 bytes)
#define SPRITE_DATA_ADDR  0x2000
#define SPRITE_BLOCK      (SPRITE_DATA_ADDR / 64)

// Screen dimensions for sprite bounds
#define SCREEN_LEFT   24
#define SCREEN_RIGHT  320
#define SCREEN_TOP    50
#define SCREEN_BOTTOM 230

// Sprite position (global for easy access)
int sprite_x = 172;
int sprite_y = 140;

// Sprite data: A simple ball/circle (24x21 pixels = 63 bytes)
const char sprite_ball[63] = {
    0x00, 0xFC, 0x00,  // Row 0
    0x03, 0xFF, 0x00,  // Row 1
    0x0F, 0xFF, 0xC0,  // Row 2
    0x1F, 0xFF, 0xE0,  // Row 3
    0x3F, 0xFF, 0xF0,  // Row 4
    0x7F, 0xFF, 0xF8,  // Row 5
    0x7F, 0xFF, 0xF8,  // Row 6
    0xFF, 0xFF, 0xFC,  // Row 7
    0xFF, 0xFF, 0xFC,  // Row 8
    0xFF, 0xFF, 0xFC,  // Row 9
    0xFF, 0xFF, 0xFC,  // Row 10
    0xFF, 0xFF, 0xFC,  // Row 11
    0xFF, 0xFF, 0xFC,  // Row 12
    0xFF, 0xFF, 0xFC,  // Row 13
    0x7F, 0xFF, 0xF8,  // Row 14
    0x7F, 0xFF, 0xF8,  // Row 15
    0x3F, 0xFF, 0xF0,  // Row 16
    0x1F, 0xFF, 0xE0,  // Row 17
    0x0F, 0xFF, 0xC0,  // Row 18
    0x03, 0xFF, 0x00,  // Row 19
    0x00, 0xFC, 0x00   // Row 20
};

// Wait for vertical blank (simple raster sync)
void wait_vsync(void) {
    while (vic.raster != 255);
    while (vic.raster == 255);
}

// Clear the screen
void clear_screen(void) {
    memset((char*)0x0400, ' ', 1000);
    memset((char*)0xd800, 1, 1000);  // White text color
}

// Initialize sprite hardware
void init_sprite(void) {
    // Copy sprite data to sprite memory
    memcpy((char*)SPRITE_DATA_ADDR, sprite_ball, 63);
    
    // Set sprite 0 pointer (at $07F8)
    *((char*)0x07F8) = SPRITE_BLOCK;
    
    // Set sprite color to white
    vic.spr_color[0] = VCOL_WHITE;
    
    // Set initial position
    vic.spr_pos[0].x = sprite_x;
    vic.spr_pos[0].y = sprite_y;
    
    // Enable sprite 0
    vic.spr_enable = 0x01;
}

// Read joystick and update sprite position
void update_sprite(void) {
    // Read joystick port 2
    joy_poll(1);
    
    // Move based on joystick input
    if (joystick_pressed(1, JOY_UP)) {
        sprite_y--;
        if (sprite_y < SCREEN_TOP) sprite_y = SCREEN_TOP;
    }
    if (joystick_pressed(1, JOY_DOWN)) {
        sprite_y++;
        if (sprite_y > SCREEN_BOTTOM) sprite_y = SCREEN_BOTTOM;
    }
    if (joystick_pressed(1, JOY_LEFT)) {
        sprite_x--;
        if (sprite_x < SCREEN_LEFT) sprite_x = SCREEN_LEFT;
    }
    if (joystick_pressed(1, JOY_RIGHT)) {
        sprite_x++;
        if (sprite_x > SCREEN_RIGHT) sprite_x = SCREEN_RIGHT;
    }
    
    // Update sprite position registers
    vic.spr_pos[0].x = sprite_x;
    vic.spr_pos[0].y = sprite_y;
    
    // Handle X position MSB (for positions > 255)
    if (sprite_x > 255) {
        vic.spr_msbx |= 0x01;
        vic.spr_pos[0].x = sprite_x - 256;
    } else {
        vic.spr_msbx &= ~0x01;
    }
}

// Main entry point
int main(void) {
    // Set screen colors
    vic.color_border = VCOL_BLACK;
    vic.color_back = VCOL_BLACK;
    
    // Clear screen
    clear_screen();
    
    // Initialize sprite
    init_sprite();
    
    // Main game loop
    while (1) {
        wait_vsync();
        update_sprite();
    }
    
    return 0;
}
