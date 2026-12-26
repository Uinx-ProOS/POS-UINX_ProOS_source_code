#ifndef PROOS_BITSET64_H
#define PROOS_BITSET64_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t *words;
    size_t    word_count;
    size_t    bit_count;
} bitset64_t;

void    bitset64_init(bitset64_t *bs, uint64_t *storage, size_t bit_count);
void    bitset64_set(bitset64_t *bs, size_t idx);
void    bitset64_clear(bitset64_t *bs, size_t idx);
int     bitset64_test(const bitset64_t *bs, size_t idx);
int64_t bitset64_find_first_zero(const bitset64_t *bs);

#endif
