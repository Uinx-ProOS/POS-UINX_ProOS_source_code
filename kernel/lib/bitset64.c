#include "lib/bitset64.h"

void bitset64_init(bitset64_t *bs, uint64_t *storage, size_t bit_count) {
    bs->words = storage;
    bs->bit_count = bit_count;
    bs->word_count = (bit_count + 63u) / 64u;
    for (size_t i = 0; i < bs->word_count; i++) bs->words[i] = 0ULL;
}

void bitset64_set(bitset64_t *bs, size_t idx) {
    if (idx < bs->bit_count) bs->words[idx / 64u] |= (1ULL << (idx % 64u));
}

void bitset64_clear(bitset64_t *bs, size_t idx) {
    if (idx < bs->bit_count) bs->words[idx / 64u] &= ~(1ULL << (idx % 64u));
}

int bitset64_test(const bitset64_t *bs, size_t idx) {
    if (idx >= bs->bit_count) return 0;
    return (bs->words[idx / 64u] & (1ULL << (idx % 64u))) != 0ULL;
}

int64_t bitset64_find_first_zero(const bitset64_t *bs) {
    for (size_t w = 0; w < bs->word_count; w++) {
        if (bs->words[w] != ~0ULL) {
            for (size_t b = 0; b < 64u; b++) {
                size_t idx = w * 64u + b;
                if (idx >= bs->bit_count) return -1;
                if (!(bs->words[w] & (1ULL << b))) return (int64_t)idx;
            }
        }
    }
    return -1;
}
