#ifndef PROOS_RT_PFIFO_H
#define PROOS_RT_PFIFO_H

#include <stdint.h>

#define PFIFO_CAP 32

typedef struct {
    uint64_t items[PFIFO_CAP];
    int      head, tail, count;
} pfifo_t;

void pfifo_init(pfifo_t *f);
int  pfifo_push(pfifo_t *f, uint64_t v);
int  pfifo_pop(pfifo_t *f, uint64_t *out);

#endif
