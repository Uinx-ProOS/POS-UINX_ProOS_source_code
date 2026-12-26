#ifndef PROOS_DEBUG_WATCHDOG64_H
#define PROOS_DEBUG_WATCHDOG64_H
#include <stdint.h>
#include <stddef.h>
#define WATCHDOG64_MAX 32U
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
} watchdog64_item_t;
typedef struct {
    watchdog64_item_t items[WATCHDOG64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} watchdog64_mgr_t;
/* Soft/hard lockup watchdog */
void watchdog64_init(watchdog64_mgr_t *m);
int  watchdog64_insert(watchdog64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  watchdog64_lookup(watchdog64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  watchdog64_update(watchdog64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  watchdog64_remove(watchdog64_mgr_t *m, uint64_t key);
int  watchdog64_mark_dirty(watchdog64_mgr_t *m, uint64_t key);
size_t watchdog64_flush_dirty(watchdog64_mgr_t *m);
size_t watchdog64_gc_oldest(watchdog64_mgr_t *m, size_t max_evict);
size_t watchdog64_active_count(const watchdog64_mgr_t *m);
int  watchdog64_validate(const watchdog64_mgr_t *m);
#endif
