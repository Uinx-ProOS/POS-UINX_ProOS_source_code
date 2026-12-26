#include "libs/ringbuf64.h"
#include <string.h>

void ringbuf64_init(ringbuf64_t *r, uint8_t *storage, size_t cap) {
    r->buf = storage; r->cap = cap; r->head = 0; r->tail = 0; r->len = 0;
}

size_t ringbuf64_write(ringbuf64_t *r, const void *src, size_t n) {
    const uint8_t *p = (const uint8_t *)src;
    size_t written = 0;
    while (written < n && r->len < r->cap) {
        r->buf[r->head] = p[written++];
        r->head = (r->head + 1) % r->cap;
        r->len++;
    }
    return written;
}

size_t ringbuf64_read(ringbuf64_t *r, void *dst, size_t n) {
    uint8_t *p = (uint8_t *)dst;
    size_t read = 0;
    while (read < n && r->len > 0) {
        p[read++] = r->buf[r->tail];
        r->tail = (r->tail + 1) % r->cap;
        r->len--;
    }
    return read;
}

size_t ringbuf64_avail(const ringbuf64_t *r) { return r ? r->len : 0; }
