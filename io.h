/* io.h - pick stations and time with switches + button, output with print for now */
#include "graphics.h"



volatile int *switches = (volatile int *) 0x04000010;
volatile int *button   = (volatile int *) 0x040000d0;

int get_sw(void)  { return *switches & 0x3FF; }   /* the 10 switches */
int get_btn(void) { return *button & 1; }         /* first button */

const int line_start[7] = {  0, 14, 26, 51,  70, 102, 137 };
const int line_end[7]   = { 13, 25, 50, 69, 101, 136, 171 };

/* Prints what the switches select every time they change.
   Returns the switch value when the button is pressed (and the value is valid).
   kind: 0 = line, 1 = station on line 'slot', 2 = plain number */
int choose(int kind, int slot, int max) {
    int prev_sw = -1;
    int prev_btn = 1;          /* 1 = button must be released first */

    while (1) {
        int sw  = get_sw();
        int btn = get_btn();

        if (sw != prev_sw) {                       /* switches changed */
            prev_sw = sw;
            if (sw > max) {
                print("  (out of range)\n");
                draw_pick_screen();     // erases old box
                error_screen();
            } else if (kind == 0) {
                print("  line ");
                print_dec(line_number[sw]);
                draw_pick_screen();     // erases old box
                pick_screen_choices(sw);
                printc('\n');
            } else if (kind == 1) {
                print("  ");
                print((char *) station_lookup[line_start[slot] + sw]);
                line_maps(slot);
                line_map_highlight(slot, sw);

                printc('\n');
            } else {
                print("  ");
                print_dec(sw);
                printc('\n');
                if (max == 23) {
                    draw_time(sw, -1);
                } else {
                    draw_time(slot, sw);
                }
            }
        }

        if (btn && !prev_btn && sw <= max) {       /* new press, valid value */
            return sw;
        }
        prev_btn = btn;
    }
}

/* Line first, then station on that line. Returns the physical station (0-99). */
int pick_station(const char *label) {
    print((char *) label);
    print(": choose line with switches, press button\n");
    int slot = choose(0, 0, 6);

    print((char *) label);
    print(": choose station on line ");
    print_dec(line_number[slot]);
    print(", press button\n");
    int pos = choose(1, slot, line_end[slot] - line_start[slot]);

    return order_to_station[line_start[slot] + pos];
}

/* Hours, then minutes. Returns minutes after 00:00. */
int pick_time(void) {
    print("Choose hour, press button\n");
    int h = choose(2, 0, 23);
    print("Choose minute, press button\n");
    int m = choose(2, h, 59);
    return h * 60 + m;
}