#include "../include/stdlib.h"
#include "../include/string.h"

#define PTLIBC_HEAP_SIZE (64 * 1024)
static uint8_t heap_buf[PTLIBC_HEAP_SIZE];
static size_t heap_off = 0;

int abs(int v) { return v < 0 ? -v : v; }

int atoi(const char *s) {
    int sign = 1, v = 0;
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '-') { sign = -1; s++; } else if (*s == '+') s++;
    while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
    return v * sign;
}

char *itoa(int v, char *buf, int base) {
    static const char *digits = "0123456789abcdef";
    int i = 0, neg = (v < 0 && base == 10);
    uint32_t u = neg ? (uint32_t)(-v) : (uint32_t)v;
    if (u == 0) buf[i++] = '0';
    while (u) { buf[i++] = digits[u % (uint32_t)base]; u /= (uint32_t)base; }
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int a = 0, b = i - 1; a < b; a++, b--) { char t = buf[a]; buf[a] = buf[b]; buf[b] = t; }
    return buf;
}

void *malloc(size_t size) {
    size = (size + 3) & ~((size_t)3);
    if (heap_off + size > PTLIBC_HEAP_SIZE) return NULL;
    void *p = &heap_buf[heap_off];
    heap_off += size;
    return p;
}

void *calloc(size_t n, size_t size) {
    size_t total = n * size;
    void *p = malloc(total);
    if (p) memset(p, 0, total);
    return p;
}

void free(void *ptr) { (void)ptr; /* template bump allocator */ }
