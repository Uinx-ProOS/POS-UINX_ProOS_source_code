#ifndef PROOS_LIBS_BITMAP64_H
#define PROOS_LIBS_BITMAP64_H
#include <stdint.h>
#include <stddef.h>
#define BITMAP64_MAX 128U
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
} bitmap64_item_t;
typedef struct {
    bitmap64_item_t items[BITMAP64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} bitmap64_mgr_t;
/* Multi-word bitmap allocator */
void bitmap64_init(bitmap64_mgr_t *m);
int  bitmap64_insert(bitmap64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  bitmap64_lookup(bitmap64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  bitmap64_update(bitmap64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  bitmap64_remove(bitmap64_mgr_t *m, uint64_t key);
int  bitmap64_mark_dirty(bitmap64_mgr_t *m, uint64_t key);
size_t bitmap64_flush_dirty(bitmap64_mgr_t *m);
size_t bitmap64_gc_oldest(bitmap64_mgr_t *m, size_t max_evict);
size_t bitmap64_active_count(const bitmap64_mgr_t *m);
int  bitmap64_validate(const bitmap64_mgr_t *m);
#endif
