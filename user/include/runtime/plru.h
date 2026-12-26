#ifndef PROOS_RT_PLRU_H
#define PROOS_RT_PLRU_H

#include <stdint.h>

#define PLRU_CAP 16

typedef struct {
    int      valid;
    uint64_t key;
    uint64_t val;
    uint64_t age;
} plru_slot_t;

typedef struct {
    plru_slot_t slots[PLRU_CAP];
    uint64_t    clock;
} plru_t;

void plru_init(plru_t *c);
void plru_put(plru_t *c, uint64_t key, uint64_t val);
int  plru_get(plru_t *c, uint64_t key, uint64_t *out_val);

#endif
