#include "lib/hash64.h"

uint64_t fnv1a_64(const char *str) {
    uint64_t h = 14695981039346656037ULL;
    for (const unsigned char *p = (const unsigned char *)str; *p; p++) {
        h ^= (uint64_t)(*p);
        h *= 1099511628211ULL;
    }
    return h;
}

static int h_eq(const char *a, const char *b) {
    while (*a && *b) { if (*a != *b) return 0; a++; b++; }
    return *a == *b;
}

void hash64_init(hash64_map_t *m) {
    m->count = 0;
    for (int i = 0; i < HASH64_CAP; i++) m->slots[i].used = 0;
}

int hash64_put(hash64_map_t *m, const char *key, uint64_t val) {
    if (!m || !key) return -1;
    uint64_t start = fnv1a_64(key) % HASH64_CAP;
    for (int i = 0; i < HASH64_CAP; i++) {
        int idx = (int)((start + (uint64_t)i) % HASH64_CAP);
        if (!m->slots[idx].used || h_eq(m->slots[idx].key, key)) {
            int k = 0;
            while (key[k] && k < 31) { m->slots[idx].key[k] = key[k]; k++; }
            m->slots[idx].key[k] = '\0';
            m->slots[idx].val = val;
            if (!m->slots[idx].used) { m->slots[idx].used = 1; m->count++; }
            return 0;
        }
    }
    return -2;
}

int hash64_get(const hash64_map_t *m, const char *key, uint64_t *out_val) {
    if (!m || !key) return -1;
    uint64_t start = fnv1a_64(key) % HASH64_CAP;
    for (int i = 0; i < HASH64_CAP; i++) {
        int idx = (int)((start + (uint64_t)i) % HASH64_CAP);
        if (!m->slots[idx].used) return -1;
        if (h_eq(m->slots[idx].key, key)) {
            if (out_val) *out_val = m->slots[idx].val;
            return 0;
        }
    }
    return -1;
}
