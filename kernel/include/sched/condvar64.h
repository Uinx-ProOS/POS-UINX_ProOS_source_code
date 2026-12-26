#ifndef PROOS_SCHED_CONDVAR64_H
#define PROOS_SCHED_CONDVAR64_H
#include <stdint.h>
#include <stddef.h>
#define CONDVAR64_MAX 32U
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
} condvar64_item_t;
typedef struct {
    condvar64_item_t items[CONDVAR64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} condvar64_mgr_t;
/* Condition variable waiter table */
void condvar64_init(condvar64_mgr_t *m);
int  condvar64_insert(condvar64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  condvar64_lookup(condvar64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  condvar64_update(condvar64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  condvar64_remove(condvar64_mgr_t *m, uint64_t key);
int  condvar64_mark_dirty(condvar64_mgr_t *m, uint64_t key);
size_t condvar64_flush_dirty(condvar64_mgr_t *m);
size_t condvar64_gc_oldest(condvar64_mgr_t *m, size_t max_evict);
size_t condvar64_active_count(const condvar64_mgr_t *m);
int  condvar64_validate(const condvar64_mgr_t *m);
#endif
