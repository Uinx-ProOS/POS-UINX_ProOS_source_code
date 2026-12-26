#include "memprot/stack_canary64.h"

static uint64_t splitmix64(uint64_t *x) {
    uint64_t z = (*x += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

void stack_canary64_init(stack_canary64_t *sc, uint64_t entropy) {
    sc->seed = entropy ^ 0x50524F4F5343414EULL;
    sc->master_canary = splitmix64(&sc->seed) & ~0xFFULL; /* NUL byte terminator */
    if (sc->master_canary == 0ULL) sc->master_canary = 0xDEADC0DEBEEFCA00ULL;
    sc->checks = 0;
    sc->violations = 0;
}

uint64_t stack_canary64_derive(stack_canary64_t *sc, uint64_t func_addr) {
    uint64_t mixed = sc->master_canary ^ (func_addr * 0x9E3779B97F4A7C15ULL);
    return (splitmix64(&mixed) & ~0xFFULL);
}

int stack_canary64_verify(stack_canary64_t *sc, uint64_t expected, uint64_t actual) {
    sc->checks++;
    uint64_t diff = expected ^ actual;
    if (diff != 0ULL) {
        sc->violations++;
        return -1;
    }
    return 0;
}
