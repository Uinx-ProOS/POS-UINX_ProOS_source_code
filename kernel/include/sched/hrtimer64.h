#ifndef PROOS_SCHED_HRTIMER64_H
#define PROOS_SCHED_HRTIMER64_H
#include <stdint.h>
#include <stddef.h>
#define HRTIMER64_MAX 64U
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
} hrtimer64_item_t;
typedef struct {
    hrtimer64_item_t items[HRTIMER64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} hrtimer64_mgr_t;
/* High-resolution monotonic timer wheel */
void hrtimer64_init(hrtimer64_mgr_t *m);
int  hrtimer64_insert(hrtimer64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  hrtimer64_lookup(hrtimer64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  hrtimer64_update(hrtimer64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  hrtimer64_remove(hrtimer64_mgr_t *m, uint64_t key);
int  hrtimer64_mark_dirty(hrtimer64_mgr_t *m, uint64_t key);
size_t hrtimer64_flush_dirty(hrtimer64_mgr_t *m);
size_t hrtimer64_gc_oldest(hrtimer64_mgr_t *m, size_t max_evict);
size_t hrtimer64_active_count(const hrtimer64_mgr_t *m);
int  hrtimer64_validate(const hrtimer64_mgr_t *m);
#endif
