/*
 * generated_hole_standard_hires_probe.c
 *
 * Standard-hires hardware probe built from one high-detail draw-list export
 * of src/tools/course_model_editor/ dogleg-left-water.
 * The source export was generated in signed 12.4 yard coordinates, then
 * projected into this compact 4-vertex standard-hires draw list so the PRG
 * can preserve the validated $4000 screen / $6000 bitmap memory layout.
 * Strict phase constraints: no AFLI, no REU, no split-screen, no tree stamps,
 * and no golfer animation.
 */

#pragma heapsize(0)
#pragma stacksize(512)
#pragma region(main, 0x0880, 0x4000, , , {code, data, bss, heap, stack})

#include <c64/vic.h>
#include <c64/memmap.h>
#include <gfx/bitmap.h>
#include <conio.h>

#define BITMAP_BASE ((char *)0x6000)
#define SCREEN_BASE ((char *)0x4000)
#define TEXT_SCREEN_BASE ((char *)0x0400)
#define TURBO_REG (*(volatile unsigned char *)0xd031)
#define CIA1_PRA (*(volatile unsigned char *)0xdc00)
#define CIA1_PRB (*(volatile unsigned char *)0xdc01)
#define CIA1_DDRA (*(volatile unsigned char *)0xdc02)
#define CIA1_DDRB (*(volatile unsigned char *)0xdc03)

#define POLY_COUNT 300
#define NUM_LEVELS 3
#define NTSC_CIA_TICKS_PER_SEC 1022727UL
#define NTSC_FRAME_TICKS 17045UL
#define PAL_FRAME_TICKS 19656UL
#define CAMERA_HORIZON 72

static const unsigned int detail_counts[NUM_LEVELS] = { 100, 200, 300 };

static const unsigned char poly_terrain[300] = {
    0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

static const unsigned char poly_xlo[1200] = {
    0, 63, 191, 129, 37, 4, 47, 254, 254, 47, 70, 232, 232, 70, 84, 217, 217, 84, 94, 207, 207, 94, 101, 199,
    199, 101, 106, 194, 194, 106, 111, 189, 189, 111, 114, 185, 185, 114, 117, 182, 182, 117, 119, 179, 179, 119, 121, 177,
    177, 121, 123, 175, 175, 123, 123, 172, 172, 123, 123, 168, 168, 123, 123, 165, 165, 123, 123, 163, 163, 123, 123, 160,
    160, 123, 123, 158, 158, 123, 123, 156, 156, 123, 123, 155, 155, 123, 123, 153, 153, 123, 123, 152, 152, 123, 125, 152,
    152, 125, 127, 152, 152, 127, 129, 153, 153, 129, 131, 154, 154, 131, 132, 154, 154, 132, 134, 155, 155, 134, 135, 155,
    155, 135, 136, 156, 156, 136, 138, 156, 156, 138, 139, 157, 157, 139, 140, 157, 157, 140, 141, 157, 157, 141, 142, 158,
    158, 142, 143, 158, 158, 143, 144, 158, 158, 144, 146, 159, 159, 146, 148, 160, 160, 148, 149, 160, 160, 149, 151, 161,
    161, 151, 153, 162, 162, 153, 154, 162, 162, 154, 155, 163, 163, 155, 157, 163, 163, 157, 158, 164, 164, 158, 159, 164,
    164, 159, 161, 165, 165, 161, 162, 165, 165, 162, 163, 166, 166, 163, 164, 166, 166, 164, 165, 166, 166, 165, 166, 167,
    167, 166, 166, 168, 167, 168, 177, 169, 167, 177, 179, 171, 167, 179, 175, 171, 167, 175, 167, 169, 167, 167, 159, 166,
    167, 159, 155, 163, 167, 155, 159, 163, 167, 159, 168, 166, 167, 167, 172, 168, 167, 172, 175, 169, 167, 175, 175, 170,
    167, 175, 171, 169, 167, 171, 167, 168, 167, 167, 162, 166, 167, 162, 159, 165, 167, 159, 159, 164, 167, 159, 162, 165,
    167, 162, 167, 166, 149, 148, 178, 154, 149, 178, 195, 163, 149, 195, 193, 166, 149, 193, 175, 162, 149, 175, 150, 154,
    149, 150, 125, 145, 149, 125, 107, 137, 149, 107, 103, 133, 149, 103, 118, 135, 149, 118, 148, 144, 178, 178, 183, 179,
    178, 183, 183, 180, 178, 183, 177, 179, 178, 177, 172, 176, 178, 172, 172, 175, 178, 172, 178, 177, 159, 159, 164, 160,
    159, 164, 162, 161, 159, 162, 156, 159, 159, 156, 155, 158, 159, 155, 159, 158, 110, 124, 145, 136, 167, 170, 171, 168,
    153, 150, 153, 156, 168, 171, 172, 169, 159, 156, 159, 162, 169, 172, 173, 170, 160, 85, 96, 158, 158, 230, 219, 156,
    156, 74, 84, 155, 155, 198, 192, 154, 154, 103, 107, 153, 153, 206, 201, 153, 153, 120, 123, 152, 152, 189, 186, 152,
    152, 109, 112, 152, 152, 176, 174, 151, 151, 121, 122, 151, 151, 185, 182, 151, 151, 130, 131, 151, 151, 175, 174, 150,
    150, 121, 122, 150, 150, 168, 167, 150, 150, 128, 129, 150, 150, 175, 174, 150, 150, 134, 135, 150, 150, 168, 168, 150,
    150, 127, 128, 150, 150, 163, 163, 149, 149, 132, 133, 149, 149, 169, 167, 148, 148, 136, 136, 147, 147, 162, 161, 147,
    147, 129, 128, 146, 146, 156, 155, 145, 145, 131, 131, 144, 144, 159, 158, 143, 143, 134, 133, 143, 143, 155, 154, 142,
    142, 128, 127, 142, 142, 150, 149, 141, 141, 130, 130, 140, 140, 153, 152, 140, 140, 132, 132, 139, 139, 149, 148, 139,
    139, 127, 127, 138, 138, 146, 145, 138, 138, 129, 129, 138, 138, 148, 148, 138, 138, 131, 132, 139, 139, 147, 147, 139,
    139, 130, 131, 140, 140, 146, 147, 141, 141, 133, 134, 141, 141, 151, 151, 142, 142, 136, 137, 143, 143, 150, 150, 143,
    143, 135, 135, 144, 144, 149, 149, 144, 144, 138, 138, 145, 145, 153, 153, 145, 145, 140, 141, 146, 146, 152, 152, 146,
    146, 139, 139, 147, 147, 151, 152, 147, 147, 141, 142, 147, 147, 155, 155, 148, 148, 143, 144, 148, 148, 154, 154, 149,
    149, 142, 143, 149, 149, 153, 154, 149, 149, 144, 145, 150, 150, 156, 156, 150, 150, 146, 147, 150, 150, 155, 156, 151,
    151, 145, 146, 151, 151, 155, 155, 152, 152, 148, 149, 153, 153, 158, 158, 153, 153, 150, 151, 154, 154, 158, 158, 155,
    155, 150, 151, 155, 155, 158, 158, 156, 156, 153, 154, 157, 157, 160, 161, 157, 157, 155, 156, 158, 158, 160, 161, 158,
    158, 155, 156, 159, 159, 161, 161, 159, 159, 157, 158, 160, 160, 162, 163, 160, 160, 159, 159, 161, 161, 163, 163, 161,
    161, 159, 160, 162, 162, 163, 163, 162, 162, 161, 161, 163, 163, 164, 165, 163, 163, 162, 163, 164, 164, 165, 165, 164,
    164, 163, 163, 164, 164, 165, 165, 165, 165, 164, 165, 165, 165, 166, 166, 166, 166, 165, 166, 166, 166, 166, 167, 166,
    166, 166, 167, 167, 167, 167, 167, 167, 63, 63, 63, 51, 63, 63, 63, 53, 0, 0, 0, 0, 0, 0, 0, 0,
    63, 63, 63, 56, 245, 3, 252, 236, 41, 22, 29, 51, 33, 11, 32, 42, 7, 14, 8, 255, 11, 20, 14, 3,
    85, 71, 73, 89, 76, 60, 73, 80, 226, 233, 230, 222, 232, 240, 237, 228, 55, 44, 47, 60, 101, 89, 97, 103,
    203, 209, 207, 201, 209, 215, 214, 207, 81, 72, 73, 83, 75, 65, 73, 78, 188, 192, 192, 186, 193, 199, 198, 191,
    98, 90, 90, 99, 91, 82, 87, 92, 202, 206, 203, 199, 178, 182, 181, 176, 108, 101, 100, 108, 101, 93, 98, 102,
    187, 190, 189, 185, 190, 193, 192, 188, 115, 110, 109, 116, 110, 103, 107, 110, 175, 178, 177, 174, 178, 182, 181, 177,
    95, 89, 89, 96, 117, 110, 114, 117, 166, 168, 168, 164, 168, 172, 171, 167, 103, 98, 98, 103, 98, 93, 96, 99,
    157, 160, 160, 157, 161, 164, 165, 161, 111, 107, 109, 113, 110, 105, 109, 111, 173, 175, 176, 173, 157, 160, 161, 158,
    121, 117, 118, 122, 118, 114, 117, 119, 169, 171, 172, 169, 172, 175, 176, 172, 128, 125, 125, 129, 126, 122, 125, 126,
    166, 168, 168, 166, 169, 172, 172, 169, 119, 116, 116, 120, 132, 128, 131, 133, 163, 165, 166, 163, 166, 169, 169, 166,
    126, 123, 123, 126, 124, 120, 123, 124, 161, 162, 163, 161, 164, 166, 166, 164, 131, 129, 129, 132, 129, 126, 128, 130,
    172, 174, 174, 172, 161, 163, 164, 161, 136, 134, 134, 137, 134, 131, 134, 135, 169, 171, 171, 169, 172, 174, 174, 172,
    143, 140, 141, 144, 141, 139, 141, 142, 167, 169, 170, 168, 170, 172, 173, 170, 138, 136, 137, 139, 148, 145, 147, 148,
    166, 167, 168, 166, 169, 170, 171, 169, 144, 142, 143, 145, 143, 141, 143, 144, 165, 166, 167, 165, 167, 169, 170, 167,
    150, 148, 148, 150, 148, 146, 148, 149, 174, 175, 176, 174, 166, 168, 168, 166, 155, 153, 153, 155, 153, 151, 153, 154,
    173, 174, 174, 173, 175, 176, 177, 175, 159, 157, 158, 160, 158, 156, 158, 159, 171, 172, 173, 171, 173, 175, 175, 173,
    155, 153, 153, 155, 162, 160, 162, 163, 170, 171, 172, 170, 172, 173, 174, 172, 159, 157, 158, 160, 158, 156, 158, 159,
};

static const unsigned char poly_xhi[300] = {
    2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 15, 0, 0, 15, 2, 0, 0, 7, 15,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

static const unsigned char poly_y[1200] = {
    128, 128, 67, 67, 124, 133, 114, 110, 110, 114, 104, 101, 101, 104, 98, 96, 96, 98, 93, 92, 92, 93, 90, 89,
    89, 90, 88, 87, 87, 88, 86, 85, 85, 86, 84, 83, 83, 84, 83, 82, 82, 83, 81, 81, 81, 81, 80, 80,
    80, 80, 79, 79, 79, 79, 79, 78, 78, 79, 78, 77, 77, 78, 77, 76, 76, 77, 76, 75, 75, 76, 75, 75,
    75, 75, 74, 74, 74, 74, 74, 73, 73, 74, 73, 73, 73, 73, 72, 72, 72, 72, 72, 71, 71, 72, 71, 71,
    71, 71, 71, 71, 71, 71, 70, 70, 70, 70, 70, 70, 70, 70, 69, 69, 69, 69, 69, 69, 69, 69, 68, 68,
    68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 79, 80, 80, 79, 79, 79, 80, 79, 79, 79,
    80, 79, 79, 79, 80, 79, 79, 79, 80, 79, 80, 80, 80, 80, 80, 80, 80, 80, 80, 80, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 70, 71, 70, 70, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 128, 130, 119, 118, 118, 116, 109, 111,
    111, 113, 107, 106, 106, 105, 101, 102, 102, 102, 99, 98, 98, 98, 95, 96, 96, 96, 94, 93, 93, 93, 91, 92,
    92, 92, 90, 90, 90, 90, 88, 89, 89, 89, 88, 87, 87, 87, 86, 86, 86, 86, 85, 85, 85, 85, 84, 84,
    84, 85, 84, 84, 84, 83, 83, 83, 83, 83, 82, 82, 82, 82, 81, 81, 81, 82, 81, 81, 81, 81, 80, 80,
    80, 80, 80, 80, 80, 80, 79, 79, 79, 79, 79, 79, 79, 79, 78, 78, 78, 79, 78, 78, 78, 78, 77, 77,
    77, 78, 77, 77, 77, 77, 76, 76, 76, 77, 76, 76, 76, 76, 75, 76, 76, 76, 75, 75, 75, 75, 75, 75,
    75, 75, 75, 74, 74, 74, 74, 74, 74, 74, 74, 74, 74, 73, 73, 73, 73, 73, 73, 73, 73, 73, 72, 73,
    73, 73, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71,
    71, 71, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 69, 69,
    69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68,
    68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 122, 122, 113, 114, 113, 113, 107, 107, 115, 116, 110, 109, 110, 110, 105, 105,
    99, 98, 96, 96, 97, 97, 94, 95, 97, 97, 95, 95, 95, 95, 93, 93, 90, 90, 89, 89, 89, 89, 87, 88,
    89, 89, 88, 88, 88, 88, 87, 87, 86, 86, 85, 85, 85, 85, 84, 84, 85, 85, 84, 84, 84, 84, 83, 83,
    82, 82, 82, 82, 82, 82, 81, 81, 82, 82, 81, 81, 81, 81, 81, 81, 80, 80, 80, 80, 80, 80, 79, 79,
    80, 80, 79, 79, 79, 80, 79, 79, 78, 78, 77, 77, 77, 77, 77, 77, 78, 78, 78, 77, 78, 78, 77, 77,
    76, 76, 75, 75, 75, 75, 75, 75, 76, 76, 76, 75, 76, 76, 75, 75, 74, 74, 74, 74, 74, 74, 74, 74,
    74, 75, 74, 74, 74, 74, 74, 73, 73, 73, 73, 73, 73, 73, 72, 72, 73, 73, 73, 73, 73, 73, 72, 72,
    72, 72, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 71, 70, 70,
    70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 69, 69, 69, 69, 69, 69, 69, 69, 69, 69,
    69, 69, 69, 69, 69, 69, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68,
    68, 68, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66, 66,
    66, 66, 66, 66, 66, 66, 67, 67, 66, 66, 66, 66, 66, 66, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
    67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67, 67,
};

/* Export summary: 300 quad records, source hole Dogleg Left Carry. */

static const char pat_solid[8] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
static const char pat_dither[8] = { 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55, 0xaa, 0x55 };
static const char pat_light_dither[8] = { 0x88, 0x22, 0x88, 0x22, 0x88, 0x22, 0x88, 0x22 };
static const char pat_dark_dither[8] = { 0x11, 0x44, 0x11, 0x44, 0x11, 0x44, 0x11, 0x44 };
static const char pat_stripe_h[8] = { 0xff, 0x00, 0xff, 0x00, 0xff, 0x00, 0xff, 0x00 };
static const char pat_stripe_v[8] = { 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99, 0x99 };
static const char pat_dots[8] = { 0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00 };
static const char pat_clear[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

static const char * terrain_patterns[6] = { pat_dark_dither, pat_stripe_v, pat_dither, pat_solid, pat_stripe_h, pat_dots };

static unsigned long normal_ticks[NUM_LEVELS];
static unsigned long turbo_ticks[NUM_LEVELS];
static unsigned int normal_ms[NUM_LEVELS];
static unsigned int turbo_ms[NUM_LEVELS];
static unsigned int normal_pal_frames[NUM_LEVELS];
static unsigned int turbo_pal_frames[NUM_LEVELS];
static unsigned int normal_ntsc_frames[NUM_LEVELS];
static unsigned int turbo_ntsc_frames[NUM_LEVELS];

static char * uint_to_str(unsigned int val)
{
    static char buf[6];
    char i = 5;
    buf[5] = 0;
    if (val == 0) { buf[4] = '0'; return &buf[4]; }
    while (val > 0 && i > 0) { --i; buf[i] = '0' + (char)(val % 10); val /= 10; }
    return &buf[i];
}

static char * ulong_to_str(unsigned long val)
{
    static char buf[11];
    char i = 10;
    buf[10] = 0;
    if (val == 0) { buf[9] = '0'; return &buf[9]; }
    while (val > 0 && i > 0) { --i; buf[i] = '0' + (char)(val % 10); val /= 10; }
    return &buf[i];
}

static void print_at(char x, char y, const char * s)
{
    gotoxy(x, y);
    while (*s) putch(*s++);
}

static void set_hires_colors(char fg, char bg)
{
    char color = (fg << 4) | bg;
    int i;
    for (i = 0; i < 1000; ++i) SCREEN_BASE[i] = color;
}

static void draw_quad(Bitmap * bm, ClipRect * clip, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, const char * pattern)
{
    int x[4], y[4];
    x[0] = x0; y[0] = y0; x[1] = x1; y[1] = y1; x[2] = x2; y[2] = y2; x[3] = x3; y[3] = y3;
    bm_polygon_fill(bm, clip, x, y, 4, pattern);
}

static void draw_background(Bitmap * bm, ClipRect * clip)
{
    draw_quad(bm, clip, 0, 0, 319, 0, 319, CAMERA_HORIZON, 0, CAMERA_HORIZON, pat_clear);
    draw_quad(bm, clip, 0, CAMERA_HORIZON, 319, CAMERA_HORIZON, 319, 199, 0, 199, pat_dark_dither);
    bm_line(bm, clip, 0, CAMERA_HORIZON, 319, CAMERA_HORIZON, 0xff, LINOP_SET);
}

static void draw_scene(Bitmap * bm, ClipRect * clip, unsigned int count)
{
    unsigned int i;
    int x[4], y[4];
    unsigned int p;
    unsigned char bits;

    bm_fill(bm, 0x00);
    draw_background(bm, clip);

    for (i = 0; i < count; ++i)
    {
        p = i << 2;
        bits = poly_xhi[i];
        x[0] = poly_xlo[p] + ((bits & 1) ? 256 : 0); y[0] = poly_y[p];
        x[1] = poly_xlo[p + 1] + ((bits & 2) ? 256 : 0); y[1] = poly_y[p + 1];
        x[2] = poly_xlo[p + 2] + ((bits & 4) ? 256 : 0); y[2] = poly_y[p + 2];
        x[3] = poly_xlo[p + 3] + ((bits & 8) ? 256 : 0); y[3] = poly_y[p + 3];
        bm_polygon_fill(bm, clip, x, y, 4, terrain_patterns[poly_terrain[i]]);
    }
}

static void start_cia_timer(void)
{
    *(volatile unsigned char *)0xdc0e = 0x00;
    *(volatile unsigned char *)0xdc0f = 0x00;
    *(volatile unsigned char *)0xdc04 = 0xff;
    *(volatile unsigned char *)0xdc05 = 0xff;
    *(volatile unsigned char *)0xdc06 = 0xff;
    *(volatile unsigned char *)0xdc07 = 0xff;
    *(volatile unsigned char *)0xdc0f = 0x51;
    *(volatile unsigned char *)0xdc0e = 0x11;
}

static unsigned long stop_cia_timer(void)
{
    unsigned int a;
    unsigned int b;
    unsigned long ticks;
    *(volatile unsigned char *)0xdc0e = 0x00;
    *(volatile unsigned char *)0xdc0f = 0x00;
    a = *(volatile unsigned char *)0xdc04;
    a |= ((unsigned int)*(volatile unsigned char *)0xdc05) << 8;
    b = *(volatile unsigned char *)0xdc06;
    b |= ((unsigned int)*(volatile unsigned char *)0xdc07) << 8;
    ticks = 65535UL - (unsigned long)a;
    ticks += (65535UL - (unsigned long)b) << 16;
    return ticks;
}

static unsigned int ticks_to_ms(unsigned long ticks)
{
    unsigned long ms = (ticks * 1000UL + NTSC_CIA_TICKS_PER_SEC / 2UL) / NTSC_CIA_TICKS_PER_SEC;
    if (ms > 65535UL) return 65535;
    return (unsigned int)ms;
}

static unsigned int ticks_to_frames(unsigned long ticks, unsigned long frame_ticks)
{
    unsigned long frames = (ticks + frame_ticks / 2UL) / frame_ticks;
    if (frames > 65535UL) return 65535;
    return (unsigned int)frames;
}

static unsigned long measure_scene(Bitmap * bm, ClipRect * clip, unsigned int count, char turbo)
{
    unsigned long elapsed;
    TURBO_REG = turbo ? 15 : 0;
    start_cia_timer();
    draw_scene(bm, clip, count);
    elapsed = stop_cia_timer();
    TURBO_REG = 0;
    return elapsed;
}

static void print_result_block(char row, char mode, unsigned int polys, unsigned long ticks, unsigned int ms, unsigned int pal, unsigned int ntsc)
{
    unsigned int sec = ms / 1000;

    textcolor(mode == 'T' ? COLOR_LT_GREEN : COLOR_YELLOW);
    gotoxy(0, row); putch(mode);
    print_at(2, row, uint_to_str(polys));
    print_at(7, row, ulong_to_str(ticks));
    textcolor(COLOR_CYAN);
    print_at(0, row + 1, "MS"); print_at(2, row + 1, uint_to_str(ms));
    print_at(8, row + 1, "S"); print_at(10, row + 1, uint_to_str(sec));
    print_at(14, row + 1, "PAL"); print_at(18, row + 1, uint_to_str(pal));
    print_at(25, row + 1, "NTSC"); print_at(30, row + 1, uint_to_str(ntsc));
}

static void print_results(void)
{
    char i;
    vic_setmode(VICM_TEXT, TEXT_SCREEN_BASE, (char *)0x1000);
    vic.color_border = VCOL_BLUE;
    vic.color_back = VCOL_BLACK;
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(2, 0, "GENERATED HOLE HIRES PROBE");
    textcolor(COLOR_LT_GREY);
    print_at(0, 2, "DOGLEG EXPORT COURSE POLYGONS");
    print_at(0, 4, "M POLYS TICKS");
    for (i = 0; i < NUM_LEVELS; ++i)
        print_result_block(6 + i * 6, 'N', detail_counts[i], normal_ticks[i], normal_ms[i], normal_pal_frames[i], normal_ntsc_frames[i]);
    print_at(0, 23, "ANY KEY: TURBO TABLE");
}

static void print_turbo_results(void)
{
    char i;
    clrscr();
    textcolor(COLOR_WHITE);
    print_at(4, 0, "TURBO RENDER TIMING");
    textcolor(COLOR_LT_GREY);
    print_at(0, 2, "C64U MENU: U64 TURBO REGISTERS");
    print_at(0, 4, "M POLYS TICKS");
    for (i = 0; i < NUM_LEVELS; ++i)
        print_result_block(6 + i * 6, 'T', detail_counts[i], turbo_ticks[i], turbo_ms[i], turbo_pal_frames[i], turbo_ntsc_frames[i]);
    textcolor(COLOR_LT_GREY);
    print_at(0, 23, "ANY KEY: VISUAL, THEN CYCLE");
}

static char raw_key_pressed(void)
{
    unsigned char old_ddra = CIA1_DDRA;
    unsigned char old_ddrb = CIA1_DDRB;
    unsigned char old_pra = CIA1_PRA;
    char row;
    char pressed = 0;
    CIA1_DDRA = 0xff;
    CIA1_DDRB = 0x00;
    for (row = 0; row < 8; ++row)
    {
        CIA1_PRA = (unsigned char)~(1 << row);
        if (CIA1_PRB != 0xff) { pressed = 1; break; }
    }
    CIA1_PRA = old_pra;
    CIA1_DDRA = old_ddra;
    CIA1_DDRB = old_ddrb;
    return pressed;
}

static void wait_for_key_release(void)
{
    while (raw_key_pressed()) ;
}

static void wait_for_keypress(void)
{
    wait_for_key_release();
    while (!raw_key_pressed()) ;
    wait_for_key_release();
}

int main(void)
{
    Bitmap bm;
    ClipRect clip;
    char i;
    char level = 0;
    char key_was_down = 0;

    mmap_trampoline();
    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_GREEN;
    vic.color_back = VCOL_BLACK;
    bm_init(&bm, BITMAP_BASE, 40, 25);
    set_hires_colors(VCOL_LT_GREEN, VCOL_BLACK);
    clip.left = 0; clip.top = 0; clip.right = 320; clip.bottom = 200;

    for (i = 0; i < NUM_LEVELS; ++i)
    {
        normal_ticks[i] = measure_scene(&bm, &clip, detail_counts[i], 0);
        normal_ms[i] = ticks_to_ms(normal_ticks[i]);
        normal_pal_frames[i] = ticks_to_frames(normal_ticks[i], PAL_FRAME_TICKS);
        normal_ntsc_frames[i] = ticks_to_frames(normal_ticks[i], NTSC_FRAME_TICKS);
    }
    for (i = 0; i < NUM_LEVELS; ++i)
    {
        turbo_ticks[i] = measure_scene(&bm, &clip, detail_counts[i], 1);
        turbo_ms[i] = ticks_to_ms(turbo_ticks[i]);
        turbo_pal_frames[i] = ticks_to_frames(turbo_ticks[i], PAL_FRAME_TICKS);
        turbo_ntsc_frames[i] = ticks_to_frames(turbo_ticks[i], NTSC_FRAME_TICKS);
    }

    TURBO_REG = 0;
    print_results();
    wait_for_keypress();
    print_turbo_results();
    wait_for_keypress();

    vic_setmode(VICM_HIRES, SCREEN_BASE, BITMAP_BASE);
    vic.color_border = VCOL_GREEN;
    vic.color_back = VCOL_BLACK;
    set_hires_colors(VCOL_LT_GREEN, VCOL_BLACK);
    TURBO_REG = 15;
    draw_scene(&bm, &clip, detail_counts[level]);
    TURBO_REG = 0;

    while (1)
    {
        char key = raw_key_pressed();
        if (key && !key_was_down)
        {
            ++level;
            if (level >= NUM_LEVELS) level = 0;
            TURBO_REG = 15;
            draw_scene(&bm, &clip, detail_counts[level]);
            TURBO_REG = 0;
            key_was_down = 1;
        }
        else if (!key)
        {
            key_was_down = 0;
        }
    }
    return 0;
}
