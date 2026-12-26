#include "../include/kernel64.h"

static volatile uint16_t *const VGA = (volatile uint16_t *)0xB8000;
static int row = 0, col = 0;
static uint8_t attr = 0x0A;

static void vga_scroll(void) {
    for (int y = 1; y < 25; y++)
        for (int x = 0; x < 80; x++)
            VGA[(y - 1) * 80 + x] = VGA[y * 80 + x];
    for (int x = 0; x < 80; x++)
        VGA[24 * 80 + x] = ((uint16_t)attr << 8) | ' ';
    row = 24;
}

static void putc_raw(char c) {
    if (c == '\n') { col = 0; if (++row >= 25) vga_scroll(); return; }
    if (c == '\r') { col = 0; return; }
    VGA[row * 80 + col] = ((uint16_t)attr << 8) | (uint8_t)c;
    if (++col >= 80) { col = 0; if (++row >= 25) vga_scroll(); }
}

void vga64_set_attr(uint8_t a) { attr = a; }
void vga64_clear(void) {
    for (int i = 0; i < 80 * 25; i++) VGA[i] = ((uint16_t)attr << 8) | ' ';
    row = col = 0;
}
void vga64_puts(const char *s) { while (s && *s) putc_raw(*s++); }
void vga64_put_hex(uint64_t v) {
    static const char *h = "0123456789ABCDEF";
    vga64_puts("0x");
    for (int i = 60; i >= 0; i -= 4) putc_raw(h[(v >> i) & 0xFu]);
}
void vga64_put_dec(uint64_t v) {
    char b[24]; int i = 0;
    if (v == 0) { putc_raw('0'); return; }
    while (v) { b[i++] = (char)('0' + (v % 10)); v /= 10; }
    while (i--) putc_raw(b[i]);
}
