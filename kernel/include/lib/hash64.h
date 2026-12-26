#ifndef PROOS_HASH64_H
#define PROOS_HASH64_H

#include <stdint.h>

#define HASH64_CAP 64

typedef struct {
    char     key[32];
    uint64_t val;
    uint8_t  used;
} hash64_entry_t;

typedef struct {
    hash64_entry_t slots[HASH64_CAP];
    int            count;
} hash64_map_t;

uint64_t fnv1a_64(const char *str);
void     hash64_init(hash64_map_t *m);
int      hash64_put(hash64_map_t *m, const char *key, uint64_t val);
int      hash64_get(const hash64_map_t *m, const char *key, uint64_t *out_val);

#endif
