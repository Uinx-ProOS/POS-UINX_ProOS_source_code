#ifndef PROOS_RT_PTERM_ANSI_H
#define PROOS_RT_PTERM_ANSI_H

#include <stddef.h>

int pansi_cursor_pos(int row, int col, char *out, size_t cap);
int pansi_fg_color(int code, char *out, size_t cap);
int pansi_clear_screen(char *out, size_t cap);

#endif
