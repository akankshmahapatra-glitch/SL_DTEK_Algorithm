#include "font.h"            // font8x8_basic[128][8]

/* Draws one 8x8 character.
   c      = the character to draw (ASCII 0-127)
   x, y   = top-left corner on the screen, in pixels
   colour = colour of the character (RRRGGGBB) */
void draw_char(unsigned char c, int x, int y, char colour) {
    if (c > 127) c = '?';                       // the basic font only has 0-127
    for (int row = 0; row < 8; row++) {
        unsigned char bits = (unsigned char) font8x8_basic[c][row];
        for (int col = 0; col < 8; col++) {
            if ((bits >> col) & 1) {
                vga[(y + row) * 320 + (x + col)] = colour;
            }
        }
    }
}

/* Draws a string, one character every 8 pixels.
   s         = the text to draw
   x, y      = top-left corner of the first character, in pixels
   colour    = colour of the text (RRRGGGBB)
   max_chars = the most characters to draw, so long text does not run off the screen */
void draw_string(const char *s, int x, int y, char colour, int max_chars) {
    int n = 0;
    while (*s && n < max_chars) {
        unsigned char c = (unsigned char) *s;
        if (c == 0xC3) {                         // first byte of å, ä, ö, Å, Ä, Ö
            s++;
            unsigned char next = (unsigned char) *s;
            if (next == 0xA5 || next == 0xA4)      c = 'a';
            else if (next == 0xB6)                 c = 'o';
            else if (next == 0x85 || next == 0x84) c = 'A';
            else if (next == 0x96)                 c = 'O';
            else                                   c = '?';
        }
        draw_char(c, x, y, colour);
        x += 8;
        n++;
        s++;
    }
}

/* Draws a number with no leading zeros.
   n      = the number to draw (0-999)
   x, y   = top-left corner of the first digit, in pixels
   colour = colour of the digits (RRRGGGBB)
   returns the x position just after the last digit */
int draw_number(int n, int x, int y, char colour) {
    if (n >= 100) { draw_char('0' + n / 100, x, y, colour); x += 8; }
    if (n >= 10)  { draw_char('0' + (n / 10) % 10, x, y, colour); x += 8; }
    draw_char('0' + n % 10, x, y, colour);
    return x + 8;
}

/* Draws a time as HH:MM.
   t      = time in minutes after midnight (values of 1440 or more wrap to the next day)
   x, y   = top-left corner of the first digit, in pixels
   colour = colour of the digits (RRRGGGBB) */
void draw_clock(int t, int x, int y, char colour) {
    t = t % 1440;
    int h = t / 60, m = t % 60;
    draw_char('0' + h / 10, x,      y, colour);
    draw_char('0' + h % 10, x + 8,  y, colour);
    draw_char(':',          x + 16, y, colour);
    draw_char('0' + m / 10, x + 24, y, colour);
    draw_char('0' + m % 10, x + 32, y, colour);
}

/* Draws a filled rectangle.
   x, y   = top-left corner, in pixels
   w, h   = width and height, in pixels
   colour = fill colour (RRRGGGBB) */
void fill_rect(int x, int y, int w, int h, char colour) {
    for (int yy = y; yy < y + h; yy++) {
        for (int xx = x; xx < x + w; xx++) {
            vga[yy * 320 + xx] = colour;
        }
    }
}

/* Finds the name of a station.
   p       = physical station number (0-99)
   returns the station's name from station_lookup, or "?" if it is not found */
const char *station_name(int p) {
    for (int k = 0; k < 172; k++) {
        if (order_to_station[k] == p) {
            return station_lookup[k];
        }
    }
    return "?";
}

/* Gives the SL colour of a line.
   slot    = line slot (0-6: lines 10, 11, 13, 14, 17, 18, 19)
   returns the colour in RRRGGGBB: blue, red or green */
char line_colour(int slot) {
    if (slot <= 1) return 0x13;      // blue  (10, 11)
    if (slot <= 3) return 0xE0;      // red   (13, 14)
    return 0x14;                     // green (17, 18, 19)
}

/* Draws the finished route on the screen.
   length = number of stations on the route (rows in route_instruct)
   start  = the chosen start time, in minutes after midnight */
void draw_route(int length, int start) {

    clear_screen();
    // Header: "Total 38 min"
    int total = route_instruct[length - 1][1] - start;
    int x = 8;
    draw_string("Total ", x, 8, 0x00, 6);
    x = draw_number(total, x + 48, 8, 0x00);
    draw_string(" min", x, 8, 0x00, 4);

    int y = 28;                                  // first leg starts here
    int s = 0;                                   // first row of the current leg

    while (s < length - 1 && y + 36 <= 240) {
        int slot = route_instruct[s + 1][3];     // line used from row s onwards

        // find the last row on this line
        int e = s + 1;
        while (e + 1 < length && route_instruct[e + 1][3] == slot) {
            e++;
        }

        // badge with the line number
        fill_rect(4, y + 10, 22, 10, line_colour(slot));
        draw_number(line_number[slot], 7, y + 11, 0xFF);

        // board station + departure time
        draw_string(station_name(route_instruct[s][0]), 32, y, 0x00, 28);
        draw_clock(route_instruct[s][2], 272, y, 0x00);

        // towards: first or last station of the line, from the direction
        const char *towards = route_instruct[s][4] == 1
                            ? station_lookup[line_start[slot]]
                            : station_lookup[line_end[slot]];
        draw_string("towards ", 32, y + 11, 0x49, 8);
        draw_string(towards, 96, y + 11, 0x49, 22);

        // alight station + arrival time
        draw_string(station_name(route_instruct[e][0]), 32, y + 22, 0x00, 28);
        draw_clock(route_instruct[e][1], 272, y + 22, 0x00);

        y += 36;

        // change at the end of this leg?
        if (e < length - 1 && y + 10 <= 240) {
            int wait = route_instruct[e][2] - route_instruct[e][1];
            draw_string("Change, wait ", 32, y, 0x49, 13);
            x = draw_number(wait, 32 + 13 * 8, y, 0x49);
            draw_string(" min", x, y, 0x49, 4);
            y += 14;
        }

        s = e;
    }
}