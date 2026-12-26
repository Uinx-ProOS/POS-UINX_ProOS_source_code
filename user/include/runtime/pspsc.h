#ifndef PROOS_RT_PSPSC_H
#define PROOS_RT_PSPSC_H

#include <stdint.h>
#include <stddef.h>

#define PSPSC_CAP 64u

typedef struct {
    uint8_t  buf[PSPSC_CAP];
    uint32_t head;
    uint32_t tail;
} pspsc_t;

void pspsc_init(pspsc_t *q);
int  pspsc_push(pspsc_t *q, uint8_t b);
int  pspsc_pop(pspsc_t *q, uint8_t *out);

#endif
