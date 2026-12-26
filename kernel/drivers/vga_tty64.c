#include "drivers/vga_tty64.h"

static uint16_t make_cell(char ch, uint8_t attr) {
    return (uint16_t)((uint8_t)ch) | ((uint16_t)attr << 8);
}

void vga_tty64_clear(vga_tty64_t *v) {
    if (!v) return;
    uint16_t blank = make_cell(' ', v->attr);
    for (int i = 0; i < VGA_ROWS * VGA_COLS; i++) v->cells[i] = blank;
    v->row = 0;
    v->col = 0;
}

void vga_tty64_init(vga_tty64_t *v, uint8_t fg, uint8_t bg) {
    if (!v) return;
    v->attr = (uint8_t)((fg & 0x0Fu) | ((bg & 0x0Fu) << 4));
    v->scrolls = 0;
    vga_tty64_clear(v);
}

static void scroll_up(vga_tty64_t *v) {
    for (int r = 1; r < VGA_ROWS; r++) {
        for (int c = 0; c < VGA_COLS; c++) {
            v->cells[(r - 1) * VGA_COLS + c] = v->cells[r * VGA_COLS + c];
        }
    }
    uint16_t blank = make_cell(' ', v->attr);
    for (int c = 0; c < VGA_COLS; c++) v->cells[(VGA_ROWS - 1) * VGA_COLS + c] = blank;
    v->row = VGA_ROWS - 1;
    v->scrolls++;
}

void vga_tty64_putc(vga_tty64_t *v, char ch) {
    if (!v) return;
    if (ch == '\n') {
        v->col = 0;
        v->row++;
    } else if (ch == '\r') {
        v->col = 0;
    } else if (ch == '\b') {
        if (v->col > 0) {
            v->col--;
            v->cells[v->row * VGA_COLS + v->col] = make_cell(' ', v->attr);
        }
    } else {
        v->cells[v->row * VGA_COLS + v->col] = make_cell(ch, v->attr);
        v->col++;
        if (v->col >= VGA_COLS) { v->col = 0; v->row++; }
    }
    if (v->row >= VGA_ROWS) scroll_up(v);
}

void vga_tty64_puts(vga_tty64_t *v, const char *s) {
    if (!v || !s) return;
    while (*s) vga_tty64_putc(v, *s++);
}

uint16_t vga_tty64_cell(const vga_tty64_t *v, uint16_t r, uint16_t c) {
    if (!v || r >= VGA_ROWS || c >= VGA_COLS) return 0;
    return v->cells[r * VGA_COLS + c];
}
