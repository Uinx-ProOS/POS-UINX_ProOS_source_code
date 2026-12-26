#ifndef PROOS_SYSD_UUID64_H
#define PROOS_SYSD_UUID64_H

#include <stdint.h>

typedef struct {
    uint8_t b[16];
} uuid64_t;

void uuid64_gen_v4(uuid64_t *u, uint64_t *rng_state);
void uuid64_format(const uuid64_t *u, char out[37]);

#endif
