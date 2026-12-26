#ifndef PROOS_SCHED_CPUIDLE64_H
#define PROOS_SCHED_CPUIDLE64_H
#include <stdint.h>
#include <stddef.h>
#define CPUIDLE64_MAX 32U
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
} cpuidle64_item_t;
typedef struct {
    cpuidle64_item_t items[CPUIDLE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} cpuidle64_mgr_t;
/* Per-CPU C-state governor accounting */
void cpuidle64_init(cpuidle64_mgr_t *m);
int  cpuidle64_insert(cpuidle64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  cpuidle64_lookup(cpuidle64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  cpuidle64_update(cpuidle64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  cpuidle64_remove(cpuidle64_mgr_t *m, uint64_t key);
int  cpuidle64_mark_dirty(cpuidle64_mgr_t *m, uint64_t key);
size_t cpuidle64_flush_dirty(cpuidle64_mgr_t *m);
size_t cpuidle64_gc_oldest(cpuidle64_mgr_t *m, size_t max_evict);
size_t cpuidle64_active_count(const cpuidle64_mgr_t *m);
int  cpuidle64_validate(const cpuidle64_mgr_t *m);
#endif
