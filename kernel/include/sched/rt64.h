#ifndef PROOS_SCHED_RT64_H
#define PROOS_SCHED_RT64_H
#include <stdint.h>
#include <stddef.h>
#define RT64_MAX 64U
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
} rt64_item_t;
typedef struct {
    rt64_item_t items[RT64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} rt64_mgr_t;
/* POSIX FIFO/RR real-time runqueue */
void rt64_init(rt64_mgr_t *m);
int  rt64_insert(rt64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  rt64_lookup(rt64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  rt64_update(rt64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  rt64_remove(rt64_mgr_t *m, uint64_t key);
int  rt64_mark_dirty(rt64_mgr_t *m, uint64_t key);
size_t rt64_flush_dirty(rt64_mgr_t *m);
size_t rt64_gc_oldest(rt64_mgr_t *m, size_t max_evict);
size_t rt64_active_count(const rt64_mgr_t *m);
int  rt64_validate(const rt64_mgr_t *m);
#endif
