#include "../include/kernel64.h"
#include "../include/io64.h"

#define COM1 0x3F8

void serial64_init(void) {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x0B);
}

void serial64_putc(char c) {
    int guard = 100000;
    while ((inb(COM1 + 5) & 0x20) == 0 && guard-- > 0) {}
    outb(COM1, (uint8_t)c);
}

void serial64_puts(const char *s) {
    while (s && *s) {
        if (*s == '\n') serial64_putc('\r');
        serial64_putc(*s++);
    }
}

void serial64_put_hex(uint64_t v) {
    static const char *h = "0123456789ABCDEF";
    serial64_puts("0x");
    for (int i = 60; i >= 0; i -= 4) serial64_putc(h[(v >> i) & 0xFu]);
}
