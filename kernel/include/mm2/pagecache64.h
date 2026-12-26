#ifndef PROOS_MM2_PAGECACHE64_H
#define PROOS_MM2_PAGECACHE64_H
#include <stdint.h>
#include <stddef.h>
#define PAGECACHE64_MAX 128U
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
} pagecache64_item_t;
typedef struct {
    pagecache64_item_t items[PAGECACHE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} pagecache64_mgr_t;
/* LRU dirty/clean kernel page cache */
void pagecache64_init(pagecache64_mgr_t *m);
int  pagecache64_insert(pagecache64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  pagecache64_lookup(pagecache64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  pagecache64_update(pagecache64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  pagecache64_remove(pagecache64_mgr_t *m, uint64_t key);
int  pagecache64_mark_dirty(pagecache64_mgr_t *m, uint64_t key);
size_t pagecache64_flush_dirty(pagecache64_mgr_t *m);
size_t pagecache64_gc_oldest(pagecache64_mgr_t *m, size_t max_evict);
size_t pagecache64_active_count(const pagecache64_mgr_t *m);
int  pagecache64_validate(const pagecache64_mgr_t *m);
#endif
