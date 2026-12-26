#ifndef PROOS_DEBUG_PERF64_H
#define PROOS_DEBUG_PERF64_H
#include <stdint.h>
#include <stddef.h>
#define PERF64_MAX 64U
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
} perf64_item_t;
typedef struct {
    perf64_item_t items[PERF64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} perf64_mgr_t;
/* Performance counter event groups */
void perf64_init(perf64_mgr_t *m);
int  perf64_insert(perf64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  perf64_lookup(perf64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  perf64_update(perf64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  perf64_remove(perf64_mgr_t *m, uint64_t key);
int  perf64_mark_dirty(perf64_mgr_t *m, uint64_t key);
size_t perf64_flush_dirty(perf64_mgr_t *m);
size_t perf64_gc_oldest(perf64_mgr_t *m, size_t max_evict);
size_t perf64_active_count(const perf64_mgr_t *m);
int  perf64_validate(const perf64_mgr_t *m);
#endif
