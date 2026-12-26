#ifndef PROOS_MEMPROT_STACK_CANARY64_H
#define PROOS_MEMPROT_STACK_CANARY64_H
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint64_t seed;
    uint64_t master_canary;
    uint64_t checks;
    uint64_t violations;
} stack_canary64_t;
void     stack_canary64_init(stack_canary64_t *sc, uint64_t entropy);
uint64_t stack_canary64_derive(stack_canary64_t *sc, uint64_t func_addr);
int      stack_canary64_verify(stack_canary64_t *sc, uint64_t expected, uint64_t actual);
#endif
