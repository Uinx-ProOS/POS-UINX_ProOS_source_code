#ifndef PROOS_MM2_PGFAULT64_H
#define PROOS_MM2_PGFAULT64_H
#include <stdint.h>
#include <stddef.h>
#define PGFAULT64_MAX 64U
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
} pgfault64_item_t;
typedef struct {
    pgfault64_item_t items[PGFAULT64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} pgfault64_mgr_t;
/* Page fault handler & CoW tracker */
void pgfault64_init(pgfault64_mgr_t *m);
int  pgfault64_insert(pgfault64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  pgfault64_lookup(pgfault64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  pgfault64_update(pgfault64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  pgfault64_remove(pgfault64_mgr_t *m, uint64_t key);
int  pgfault64_mark_dirty(pgfault64_mgr_t *m, uint64_t key);
size_t pgfault64_flush_dirty(pgfault64_mgr_t *m);
size_t pgfault64_gc_oldest(pgfault64_mgr_t *m, size_t max_evict);
size_t pgfault64_active_count(const pgfault64_mgr_t *m);
int  pgfault64_validate(const pgfault64_mgr_t *m);
#endif
