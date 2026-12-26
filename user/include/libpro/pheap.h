#ifndef PROOS_LIBPRO_PHEAP_H
#define PROOS_LIBPRO_PHEAP_H

#include <stdint.h>

#define PHEAP64_CAP 64

typedef struct {
    int32_t  prio;
    uint32_t val;
} pheap64_item_t;

typedef struct {
    pheap64_item_t data[PHEAP64_CAP];
    int            len;
} pheap64_t;

void pheap64_init(pheap64_t *h);
int  pheap64_push(pheap64_t *h, int32_t prio, uint32_t val);
int  pheap64_pop(pheap64_t *h, pheap64_item_t *out);

#endif
