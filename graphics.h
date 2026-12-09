#include "sprites1.h"
#include "errorpick.h"
#include "linemaps.h"
#include "linemapshighlight.h"
#include "error.h"
#include "time.h"
#include "big_digits.h"

#define BIG_W 24    // width in pixels
#define BIG_H 32    // height in pixels both of the big numbers in the pick time

volatile char *vga = (volatile char *) 0x08000000;

const int line_box[7][4] = {
    { 11,  83, 60, 38},   // 10
    { 89,  83, 59, 38},   // 11
    {166,  83, 59, 38},   // 13
    {244,  83, 59, 38},   // 14
    { 22, 167, 77, 37},   // 17
    {121, 167, 78, 37},   // 18
    {220, 167, 77, 37},   // 19
};

void clear_screen() {
    for (int i = 0; i < 320 * 240; i++) {
        vga[i] = 0xFF;
    }
}

void draw_pick_screen() {
    for (int y = 0; y < 240; y++) {
        for (int x = 0; x < 320; x++) {
            vga[y * 320 + x] = pick[y][x];
        }
    }
}

void error_screen() {
    for (int y = 0; y < 240; y++) {
        for (int x = 0; x < 320; x++) {
            vga[y * 320 + x] = error[y][x];
        }
    }   
}

void pick_screen_choices(int index) {

    int bx = line_box[index][0] - 3;   // start 3 pixels outside the button
    int by = line_box[index][1] - 3;
    int bw = line_box[index][2] + 6;
    int bh = line_box[index][3] + 6;
    int t  = 2;                         // outline thickness

    for (int y = by; y < by + bh; y++) {
        for (int x = bx; x < bx + bw; x++) {
            // only the edges: within t pixels of the top, bottom, left or right
            if (y < by + t || y >= by + bh - t || x < bx + t || x >= bx + bw - t) {
                vga[y * 320 + x] = 0xFC;   // yellow
            }
        }
    }
}

void line_maps(int index) {
    for (int y = 0; y < 240; y++) {
        for (int x = 0; x < 320; x++) {
            if (index == 0) {
                vga[y * 320 + x] = map10[y][x];
            } else if (index == 1) {
                vga[y * 320 + x] = map11[y][x];
            } else if (index == 2) {
                vga[y * 320 + x] = map13[y][x];
            } else if (index == 3) {
                vga[y * 320 + x] = map14[y][x];
            } else if (index == 4) {
                vga[y * 320 + x] = map17[y][x];
            } else if (index == 5) {
                vga[y * 320 + x] = map18[y][x];
            } else if (index == 6) {
                vga[y * 320 + x] = map19[y][x];
            }
        }
    }
}

void line_map_highlight(int slot, int pos) {
    int cx = station_circle[slot][pos][0];   // centre of the station's circle
    int cy = station_circle[slot][pos][1];

    for (int dy = -8; dy <= 8; dy++) {
        for (int dx = -8; dx <= 8; dx++) {
            int d = dx * dx + dy * dy;        // squared distance from the centre
            if (d >= 36 && d <= 64) {         // between radius 6 and 8: the ring
                vga[(cy + dy) * 320 + (cx + dx)] = 0xFC;   // yellow
            }
        }
    }
}

/* Draws one big character (24x32) with its top-left corner at (x, y).
   d = 0-9 for digits, 10 for the colon. */
void draw_big(int d, int x, int y, char colour) {
    for (int row = 0; row < BIG_H; row++) {
        unsigned int bits = big_digits[d][row];
        for (int col = 0; col < BIG_W; col++) {
            if ((bits >> col) & 1) {
                vga[(y + row) * 320 + (x + col)] = colour;
            }
        }
    }
}

void draw_time(int h, int m) {
    for (int y = 0; y < 240; y++) {
        for (int x = 0; x < 320; x++) {
            vga[y * 320 + x] = time[y][x];
        }
    }               

    draw_big(h / 10, 100, 104, 0x00);       // hour, tens
    draw_big(h % 10, 124, 104, 0x00);       // hour, ones
    draw_big(10,     148, 104, 0x00);       // colon

    if (m >= 0) {
        draw_big(m / 10, 172, 104, 0x00);   // minute, tens
        draw_big(m % 10, 196, 104, 0x00);   // minute, ones
    }
}