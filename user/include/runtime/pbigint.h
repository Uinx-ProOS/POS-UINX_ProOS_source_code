#ifndef PROOS_RT_PBIGINT_H
#define PROOS_RT_PBIGINT_H

#include <stdint.h>

typedef struct {
    uint64_t w[4]; /* little-endian 256-bit */
} u256_t;

void u256_from_u64(u256_t *a, uint64_t v);
int  u256_add(u256_t *out, const u256_t *a, const u256_t *b);
int  u256_sub(u256_t *out, const u256_t *a, const u256_t *b);
int  u256_cmp(const u256_t *a, const u256_t *b);

#endif
