#ifndef PROOS_FS2_BPTREE64_H
#define PROOS_FS2_BPTREE64_H

#include <stdint.h>

#define BPT64_CAP 64

typedef struct {
    uint64_t key;
    uint64_t val;
} bpt64_kv_t;

typedef struct {
    bpt64_kv_t items[BPT64_CAP];
    int        len;
} bpt64_index_t;

void bpt64_init(bpt64_index_t *t);
int  bpt64_put(bpt64_index_t *t, uint64_t key, uint64_t val);
int  bpt64_get(const bpt64_index_t *t, uint64_t key, uint64_t *out_val);

#endif
