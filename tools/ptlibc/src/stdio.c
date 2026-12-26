#include <stdarg.h>
#include "../include/stdio.h"
#include "../include/unistd.h"
#include "../include/string.h"

int putchar(int c) { char ch = (char)c; return write(1, &ch, 1) == 1 ? c : -1; }
int puts(const char *s) { write(1, s, strlen(s)); return putchar('\n'); }

static void print_uint(uint32_t v, uint32_t base) {
    static const char *hex = "0123456789abcdef";
    char buf[32]; int i = 0;
    if (v == 0) { putchar('0'); return; }
    while (v) { buf[i++] = hex[v % base]; v /= base; }
    while (i--) putchar(buf[i]);
}

int printf(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int count = 0;
    for (; *fmt; fmt++) {
        if (*fmt != '%') { putchar(*fmt); count++; continue; }
        fmt++;
        if (*fmt == '%') { putchar('%'); count++; }
        else if (*fmt == 'c') { putchar(va_arg(ap, int)); count++; }
        else if (*fmt == 's') { const char *s = va_arg(ap, const char *); if (!s) s = "(null)"; write(1, s, strlen(s)); count += (int)strlen(s); }
        else if (*fmt == 'd') { int v = va_arg(ap, int); if (v < 0) { putchar('-'); v = -v; } print_uint((uint32_t)v, 10); count++; }
        else if (*fmt == 'u') { print_uint(va_arg(ap, uint32_t), 10); count++; }
        else if (*fmt == 'x') { print_uint(va_arg(ap, uint32_t), 16); count++; }
    }
    va_end(ap);
    return count;
}
