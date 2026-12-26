#ifndef PROOS_SCHED_WORKQ64_H
#define PROOS_SCHED_WORKQ64_H
#include <stdint.h>
#include <stddef.h>
#define WORKQ64_MAX 64U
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
} workq64_item_t;
typedef struct {
    workq64_item_t items[WORKQ64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} workq64_mgr_t;
/* Deferred kernel workqueue */
void workq64_init(workq64_mgr_t *m);
int  workq64_insert(workq64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  workq64_lookup(workq64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  workq64_update(workq64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  workq64_remove(workq64_mgr_t *m, uint64_t key);
int  workq64_mark_dirty(workq64_mgr_t *m, uint64_t key);
size_t workq64_flush_dirty(workq64_mgr_t *m);
size_t workq64_gc_oldest(workq64_mgr_t *m, size_t max_evict);
size_t workq64_active_count(const workq64_mgr_t *m);
int  workq64_validate(const workq64_mgr_t *m);
#endif
