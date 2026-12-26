#ifndef PROOS_PRNG64_H
#define PROOS_PRNG64_H

#include <stdint.h>

typedef struct {
    uint64_t state;
} prng64_t;

void     prng64_seed(prng64_t *rng, uint64_t seed);
uint64_t prng64_next(prng64_t *rng);
uint64_t prng64_range(prng64_t *rng, uint64_t max_exclusive);

#endif
