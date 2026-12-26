#include "fs2/bloom64.h"
#include <string.h>

static uint32_t h1(const uint8_t *p, uint32_t n) {
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; }
    return h;
}

static uint32_t h2(const uint8_t *p, uint32_t n) {
    uint32_t h = 5381u;
    for (uint32_t i = 0; i < n; i++) h = ((h << 5) + h) + p[i];
    return h | 1u;
}

void bloom64_init(bloom64_t *b) {
    if (!b) return;
    memset(b, 0, sizeof(*b));
}

void bloom64_add(bloom64_t *b, const void *data, uint32_t len) {
    if (!b || !data) return;
    uint32_t a = h1((const uint8_t *)data, len);
    uint32_t c = h2((const uint8_t *)data, len);
    for (uint32_t k = 0; k < 3u; k++) {
        uint32_t bit = (a + k * c) % BLOOM64_BITS;
        b->bits[bit >> 3] |= (uint8_t)(1u << (bit & 7u));
    }
    b->inserts++;
}

int bloom64_might_contain(const bloom64_t *b, const void *data, uint32_t len) {
    if (!b || !data) return 0;
    uint32_t a = h1((const uint8_t *)data, len);
    uint32_t c = h2((const uint8_t *)data, len);
    for (uint32_t k = 0; k < 3u; k++) {
        uint32_t bit = (a + k * c) % BLOOM64_BITS;
        if (!(b->bits[bit >> 3] & (uint8_t)(1u << (bit & 7u)))) return 0;
    }
    return 1;
}
