#include "crypto/prng64.h"

void prng64_seed(prng64_t *rng, uint64_t seed) {
    rng->state = seed ? seed : 0x9E3779B97F4A7C15ULL;
}

uint64_t prng64_next(prng64_t *rng) {
    uint64_t x = rng->state;
    if (x == 0) x = 0x9E3779B97F4A7C15ULL;
    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    rng->state = x;
    return x * 0x2545F4914F6CDD1DULL;
}

uint64_t prng64_range(prng64_t *rng, uint64_t max_exclusive) {
    if (max_exclusive == 0) return 0;
    return prng64_next(rng) % max_exclusive;
}
