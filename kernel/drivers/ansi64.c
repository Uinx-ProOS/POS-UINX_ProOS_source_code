#include "drivers/ansi64.h"

void ansi64_init(ansi64_t *a, int32_t rows, int32_t cols) {
    a->state = ANSI_ST_TEXT;
    a->param_count = 0;
    a->cur_param = 0;
    a->has_digit = 0;
    a->row = 0;
    a->col = 0;
    a->rows = rows > 0 ? rows : 25;
    a->cols = cols > 0 ? cols : 80;
    a->fg = 7;
    a->bg = 0;
    a->bold = 0;
    a->clear_screen_count = 0;
    a->clear_line_count = 0;
}

static void apply_sgr(ansi64_t *a) {
    if (a->param_count == 0) {
        a->fg = 7; a->bg = 0; a->bold = 0;
        return;
    }
    for (int i = 0; i < a->param_count; i++) {
        int p = a->params[i];
        if (p == 0) { a->fg = 7; a->bg = 0; a->bold = 0; }
        else if (p == 1) a->bold = 1;
        else if (p >= 30 && p <= 37) a->fg = (uint8_t)(p - 30);
        else if (p >= 40 && p <= 47) a->bg = (uint8_t)(p - 40);
        else if (p >= 90 && p <= 97) a->fg = (uint8_t)((p - 90) + 8);
    }
}

static void apply_csi(ansi64_t *a, char cmd) {
    if (a->has_digit && a->param_count < 8) {
        a->params[a->param_count++] = a->cur_param;
    }
    if (cmd == 'm') {
        apply_sgr(a);
    } else if (cmd == 'H' || cmd == 'f') {
        int32_t r = (a->param_count >= 1 && a->params[0] > 0) ? a->params[0] - 1 : 0;
        int32_t c = (a->param_count >= 2 && a->params[1] > 0) ? a->params[1] - 1 : 0;
        if (r >= a->rows) r = a->rows - 1;
        if (c >= a->cols) c = a->cols - 1;
        a->row = r; a->col = c;
    } else if (cmd == 'J') {
        int mode = (a->param_count >= 1) ? a->params[0] : 0;
        if (mode == 2) { a->row = 0; a->col = 0; a->clear_screen_count++; }
    } else if (cmd == 'K') {
        a->clear_line_count++;
    } else if (cmd == 'A') {
        int d = (a->param_count >= 1 && a->params[0] > 0) ? a->params[0] : 1;
        a->row = (a->row >= d) ? (a->row - d) : 0;
    } else if (cmd == 'B') {
        int d = (a->param_count >= 1 && a->params[0] > 0) ? a->params[0] : 1;
        a->row = (a->row + d < a->rows) ? (a->row + d) : (a->rows - 1);
    } else if (cmd == 'C') {
        int d = (a->param_count >= 1 && a->params[0] > 0) ? a->params[0] : 1;
        a->col = (a->col + d < a->cols) ? (a->col + d) : (a->cols - 1);
    } else if (cmd == 'D') {
        int d = (a->param_count >= 1 && a->params[0] > 0) ? a->params[0] : 1;
        a->col = (a->col >= d) ? (a->col - d) : 0;
    }
    a->param_count = 0;
    a->cur_param = 0;
    a->has_digit = 0;
}

int ansi64_feed(ansi64_t *a, char ch, char *out_printable) {
    if (a->state == ANSI_ST_TEXT) {
        if (ch == 0x1B) { a->state = ANSI_ST_ESC; return 0; }
        if (out_printable) *out_printable = ch;
        if (ch == '\r') a->col = 0;
        else if (ch == '\n') { a->col = 0; if (a->row + 1 < a->rows) a->row++; }
        else if (ch == '\b') { if (a->col > 0) a->col--; }
        else {
            a->col++;
            if (a->col >= a->cols) { a->col = 0; if (a->row + 1 < a->rows) a->row++; }
        }
        return 1;
    }
    if (a->state == ANSI_ST_ESC) {
        if (ch == '[') {
            a->state = ANSI_ST_CSI;
            a->param_count = 0;
            a->cur_param = 0;
            a->has_digit = 0;
        } else {
            a->state = ANSI_ST_TEXT;
        }
        return 0;
    }
    if (ch >= '0' && ch <= '9') {
        a->cur_param = a->cur_param * 10 + (ch - '0');
        a->has_digit = 1;
        return 0;
    }
    if (ch == ';') {
        if (a->param_count < 8) a->params[a->param_count++] = a->cur_param;
        a->cur_param = 0;
        a->has_digit = 0;
        return 0;
    }
    if (ch >= 0x40 && ch <= 0x7E) {
        apply_csi(a, ch);
        a->state = ANSI_ST_TEXT;
    }
    return 0;
}
