#ifndef PROOS_SYSD_RINGLOG64_H
#define PROOS_SYSD_RINGLOG64_H

#include <stdint.h>
#include <stddef.h>

#define RLOG64_CAP 256u

typedef struct {
    uint8_t  buf[RLOG64_CAP];
    uint32_t head;
    uint32_t tail;
    uint32_t len;
} ringlog64_t;

void ringlog64_init(ringlog64_t *r);
void ringlog64_write(ringlog64_t *r, const uint8_t *data, size_t n);
int  ringlog64_read(ringlog64_t *r, uint8_t *dst, size_t max_n);

#endif
