#include "runtime/pbigint.h"

void u256_from_u64(u256_t *a, uint64_t v) {
    a->w[0] = v; a->w[1] = 0; a->w[2] = 0; a->w[3] = 0;
}

int u256_add(u256_t *out, const u256_t *a, const u256_t *b) {
    uint64_t carry = 0;
    for (int i = 0; i < 4; i++) {
        uint64_t s1 = a->w[i] + b->w[i];
        uint64_t c1 = (s1 < a->w[i]) ? 1ULL : 0ULL;
        uint64_t s2 = s1 + carry;
        uint64_t c2 = (s2 < s1) ? 1ULL : 0ULL;
        out->w[i] = s2;
        carry = c1 | c2;
    }
    return (int)carry;
}

int u256_sub(u256_t *out, const u256_t *a, const u256_t *b) {
    uint64_t borrow = 0;
    for (int i = 0; i < 4; i++) {
        uint64_t d1 = a->w[i] - b->w[i];
        uint64_t br1 = (a->w[i] < b->w[i]) ? 1ULL : 0ULL;
        uint64_t d2 = d1 - borrow;
        uint64_t br2 = (d1 < borrow) ? 1ULL : 0ULL;
        out->w[i] = d2;
        borrow = br1 | br2;
    }
    return (int)borrow;
}

int u256_cmp(const u256_t *a, const u256_t *b) {
    for (int i = 3; i >= 0; i--) {
        if (a->w[i] != b->w[i]) return (a->w[i] < b->w[i]) ? -1 : 1;
    }
    return 0;
}
