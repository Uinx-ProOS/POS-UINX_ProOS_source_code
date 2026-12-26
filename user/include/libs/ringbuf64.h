#ifndef PROOS_LIBS_RINGBUF64_H
#define PROOS_LIBS_RINGBUF64_H
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint8_t *buf;
    size_t cap;
    size_t head;
    size_t tail;
    size_t len;
} ringbuf64_t;
void   ringbuf64_init(ringbuf64_t *r, uint8_t *storage, size_t cap);
size_t ringbuf64_write(ringbuf64_t *r, const void *src, size_t n);
size_t ringbuf64_read(ringbuf64_t *r, void *dst, size_t n);
size_t ringbuf64_avail(const ringbuf64_t *r);
#endif
