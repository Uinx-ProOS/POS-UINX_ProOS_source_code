#ifndef PROOS_SCHED_WAITQ64_H
#define PROOS_SCHED_WAITQ64_H
#include <stdint.h>
#include <stddef.h>
#define WAITQ64_MAX 64U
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
} waitq64_item_t;
typedef struct {
    waitq64_item_t items[WAITQ64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} waitq64_mgr_t;
/* Waitqueue wakeup ring */
void waitq64_init(waitq64_mgr_t *m);
int  waitq64_insert(waitq64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  waitq64_lookup(waitq64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  waitq64_update(waitq64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  waitq64_remove(waitq64_mgr_t *m, uint64_t key);
int  waitq64_mark_dirty(waitq64_mgr_t *m, uint64_t key);
size_t waitq64_flush_dirty(waitq64_mgr_t *m);
size_t waitq64_gc_oldest(waitq64_mgr_t *m, size_t max_evict);
size_t waitq64_active_count(const waitq64_mgr_t *m);
int  waitq64_validate(const waitq64_mgr_t *m);
#endif
