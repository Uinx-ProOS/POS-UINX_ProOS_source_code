#include "libpro/pmap.h"
#include <string.h>

static uint64_t fnv1a(const char *s) {
    uint64_t h = 1469598103934665603ULL;
    while (*s) {
        h ^= (uint8_t)*s++;
        h *= 1099511628211ULL;
    }
    return h;
}

void pmap64_init(pmap64_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
}

int pmap64_set(pmap64_t *m, const char *key, uint64_t val) {
    if (!m || !key) return -1;
    uint32_t start = (uint32_t)(fnv1a(key) % PMAP64_CAP);
    int tomb = -1;
    for (uint32_t i = 0; i < PMAP64_CAP; i++) {
        uint32_t idx = (start + i) % PMAP64_CAP;
        pmap64_slot_t *s = &m->slots[idx];
        if (s->state == 1 && strcmp(s->key, key) == 0) {
            s->val = val;
            return 0;
        }
        if (s->state == 2 && tomb < 0) tomb = (int)idx;
        if (s->state == 0) {
            uint32_t put = (tomb >= 0) ? (uint32_t)tomb : idx;
            size_t n = strlen(key);
            if (n >= sizeof(m->slots[put].key)) n = sizeof(m->slots[put].key) - 1u;
            memcpy(m->slots[put].key, key, n);
            m->slots[put].key[n] = '\0';
            m->slots[put].val = val;
            m->slots[put].state = 1;
            m->count++;
            return 0;
        }
    }
    return -1;
}

int pmap64_get(const pmap64_t *m, const char *key, uint64_t *out_val) {
    if (!m || !key) return -1;
    uint32_t start = (uint32_t)(fnv1a(key) % PMAP64_CAP);
    for (uint32_t i = 0; i < PMAP64_CAP; i++) {
        uint32_t idx = (start + i) % PMAP64_CAP;
        const pmap64_slot_t *s = &m->slots[idx];
        if (s->state == 0) return -1;
        if (s->state == 1 && strcmp(s->key, key) == 0) {
            if (out_val) *out_val = s->val;
            return 0;
        }
    }
    return -1;
}

int pmap64_del(pmap64_t *m, const char *key) {
    if (!m || !key) return -1;
    uint32_t start = (uint32_t)(fnv1a(key) % PMAP64_CAP);
    for (uint32_t i = 0; i < PMAP64_CAP; i++) {
        uint32_t idx = (start + i) % PMAP64_CAP;
        pmap64_slot_t *s = &m->slots[idx];
        if (s->state == 0) return -1;
        if (s->state == 1 && strcmp(s->key, key) == 0) {
            s->state = 2;
            m->count--;
            return 0;
        }
    }
    return -1;
}
