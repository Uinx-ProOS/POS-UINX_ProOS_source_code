#ifndef PROOS_DRV_VGA_TTY64_H
#define PROOS_DRV_VGA_TTY64_H

#include <stdint.h>

#define VGA_COLS 80
#define VGA_ROWS 25

typedef struct {
    uint16_t cells[VGA_ROWS * VGA_COLS];
    uint16_t row;
    uint16_t col;
    uint8_t  attr;
    uint64_t scrolls;
} vga_tty64_t;

void     vga_tty64_init(vga_tty64_t *v, uint8_t fg, uint8_t bg);
void     vga_tty64_clear(vga_tty64_t *v);
void     vga_tty64_putc(vga_tty64_t *v, char ch);
void     vga_tty64_puts(vga_tty64_t *v, const char *s);
uint16_t vga_tty64_cell(const vga_tty64_t *v, uint16_t r, uint16_t c);

#endif
