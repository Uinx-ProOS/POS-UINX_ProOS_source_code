#ifndef PROOS_MM2_ZSWAP64_H
#define PROOS_MM2_ZSWAP64_H
#include <stdint.h>
#include <stddef.h>
#define ZSWAP64_MAX 64U
typedef struct {
    uint64_t id;
    uint64_t key;
    uint64_t value;
    uint64_t ts;
    uint32_t flags;
    uint32_t refcnt;
    uint8_t  valid;
    uint8_t  dirty;
    char     name[32];
} zswap64_item_t;
typedef struct {
    zswap64_item_t items[ZSWAP64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} zswap64_mgr_t;
/* Compressed swap pool tracker */
void zswap64_init(zswap64_mgr_t *m);
int  zswap64_insert(zswap64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  zswap64_lookup(zswap64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  zswap64_update(zswap64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  zswap64_remove(zswap64_mgr_t *m, uint64_t key);
int  zswap64_mark_dirty(zswap64_mgr_t *m, uint64_t key);
size_t zswap64_flush_dirty(zswap64_mgr_t *m);
size_t zswap64_gc_oldest(zswap64_mgr_t *m, size_t max_evict);
size_t zswap64_active_count(const zswap64_mgr_t *m);
int  zswap64_validate(const zswap64_mgr_t *m);
#endif
