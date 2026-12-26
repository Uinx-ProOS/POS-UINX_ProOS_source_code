#ifndef PROOS_LIBS_SKIPLIST64_H
#define PROOS_LIBS_SKIPLIST64_H
#include <stdint.h>
#include <stddef.h>
#define SKIPLIST64_MAX 128U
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
} skiplist64_item_t;
typedef struct {
    skiplist64_item_t items[SKIPLIST64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} skiplist64_mgr_t;
/* Probabilistic ordered list */
void skiplist64_init(skiplist64_mgr_t *m);
int  skiplist64_insert(skiplist64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  skiplist64_lookup(skiplist64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  skiplist64_update(skiplist64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  skiplist64_remove(skiplist64_mgr_t *m, uint64_t key);
int  skiplist64_mark_dirty(skiplist64_mgr_t *m, uint64_t key);
size_t skiplist64_flush_dirty(skiplist64_mgr_t *m);
size_t skiplist64_gc_oldest(skiplist64_mgr_t *m, size_t max_evict);
size_t skiplist64_active_count(const skiplist64_mgr_t *m);
int  skiplist64_validate(const skiplist64_mgr_t *m);
#endif
