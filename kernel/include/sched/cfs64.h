#ifndef PROOS_SCHED_CFS64_H
#define PROOS_SCHED_CFS64_H
#include <stdint.h>
#include <stddef.h>
#define CFS64_MAX 64U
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
} cfs64_item_t;
typedef struct {
    cfs64_item_t items[CFS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} cfs64_mgr_t;
/* Completely Fair Scheduler vruntime runqueue */
void cfs64_init(cfs64_mgr_t *m);
int  cfs64_insert(cfs64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  cfs64_lookup(cfs64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  cfs64_update(cfs64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  cfs64_remove(cfs64_mgr_t *m, uint64_t key);
int  cfs64_mark_dirty(cfs64_mgr_t *m, uint64_t key);
size_t cfs64_flush_dirty(cfs64_mgr_t *m);
size_t cfs64_gc_oldest(cfs64_mgr_t *m, size_t max_evict);
size_t cfs64_active_count(const cfs64_mgr_t *m);
int  cfs64_validate(const cfs64_mgr_t *m);
#endif
