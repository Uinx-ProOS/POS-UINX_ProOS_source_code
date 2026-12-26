#ifndef PROOS_MM2_KMEMPOOL64_H
#define PROOS_MM2_KMEMPOOL64_H
#include <stdint.h>
#include <stddef.h>
#define KMEMPOOL64_MAX 64U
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
} kmempool64_item_t;
typedef struct {
    kmempool64_item_t items[KMEMPOOL64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} kmempool64_mgr_t;
/* Fixed-size kernel object pool */
void kmempool64_init(kmempool64_mgr_t *m);
int  kmempool64_insert(kmempool64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  kmempool64_lookup(kmempool64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  kmempool64_update(kmempool64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  kmempool64_remove(kmempool64_mgr_t *m, uint64_t key);
int  kmempool64_mark_dirty(kmempool64_mgr_t *m, uint64_t key);
size_t kmempool64_flush_dirty(kmempool64_mgr_t *m);
size_t kmempool64_gc_oldest(kmempool64_mgr_t *m, size_t max_evict);
size_t kmempool64_active_count(const kmempool64_mgr_t *m);
int  kmempool64_validate(const kmempool64_mgr_t *m);
#endif
