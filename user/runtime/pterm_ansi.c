#include "runtime/pterm_ansi.h"
#include <stdio.h>

int pansi_cursor_pos(int row, int col, char *out, size_t cap) {
    if (!out || cap == 0) return -1;
    return snprintf(out, cap, "\x1b[%d;%dH", row, col);
}

int pansi_fg_color(int code, char *out, size_t cap) {
    if (!out || cap == 0) return -1;
    return snprintf(out, cap, "\x1b[38;5;%dm", code & 0xFF);
}

int pansi_clear_screen(char *out, size_t cap) {
    if (!out || cap == 0) return -1;
    return snprintf(out, cap, "\x1b[2J\x1b[H");
}
