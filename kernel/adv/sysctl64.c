#include "adv/sysctl64.h"
#include <string.h>

void sysctl64_init(sysctl64_t *s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
}

int sysctl64_define(sysctl64_t *s, const char *key, int64_t val, int readonly) {
    if (!s || !key) return -1;
    for (int i = 0; i < SYSCTL64_MAX; i++) {
        if (s->ents[i].used && strcmp(s->ents[i].key, key) == 0) return -1;
    }
    for (int i = 0; i < SYSCTL64_MAX; i++) {
        if (!s->ents[i].used) {
            s->ents[i].used = 1;
            s->ents[i].readonly = readonly;
            s->ents[i].val = val;
            size_t n = strlen(key);
            if (n >= sizeof(s->ents[i].key)) n = sizeof(s->ents[i].key) - 1u;
            memcpy(s->ents[i].key, key, n);
            s->ents[i].key[n] = '\0';
            return 0;
        }
    }
    return -1;
}

int sysctl64_get(const sysctl64_t *s, const char *key, int64_t *out_val) {
    if (!s || !key) return -1;
    for (int i = 0; i < SYSCTL64_MAX; i++) {
        if (s->ents[i].used && strcmp(s->ents[i].key, key) == 0) {
            if (out_val) *out_val = s->ents[i].val;
            return 0;
        }
    }
    return -1;
}

int sysctl64_set(sysctl64_t *s, const char *key, int64_t val) {
    if (!s || !key) return -1;
    for (int i = 0; i < SYSCTL64_MAX; i++) {
        if (s->ents[i].used && strcmp(s->ents[i].key, key) == 0) {
            if (s->ents[i].readonly) return -2;
            s->ents[i].val = val;
            return 0;
        }
    }
    return -1;
}
