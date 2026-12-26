#include "../include/kernel.h"
static uint16_t *const VGA = (uint16_t *)0xB8000;
static int row = 0, col = 0;
static uint8_t attr = 0x0F;

static void putc_raw(char c) {
    if (c == '\n') { col = 0; if (++row >= 25) row = 0; return; }
    VGA[row * 80 + col] = ((uint16_t)attr << 8) | (uint8_t)c;
    if (++col >= 80) { col = 0; if (++row >= 25) row = 0; }
}
void vga_clear(void) {
    for (int i = 0; i < 80 * 25; i++) VGA[i] = ((uint16_t)attr << 8) | ' ';
    row = col = 0;
}
void vga_puts(const char *s) { while (*s) putc_raw(*s++); }
void vga_put_hex(uint32_t v) {
    static const char *h = "0123456789ABCDEF";
    vga_puts("0x");
    for (int i = 28; i >= 0; i -= 4) putc_raw(h[(v >> i) & 0xF]);
}
void vga_put_dec(uint32_t v) {
    char b[16]; int i = 0;
    if (v == 0) { putc_raw('0'); return; }
    while (v) { b[i++] = (char)('0' + (v % 10)); v /= 10; }
    while (i--) putc_raw(b[i]);
}
