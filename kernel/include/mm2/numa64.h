#ifndef PROOS_MM2_NUMA64_H
#define PROOS_MM2_NUMA64_H
#include <stdint.h>
#include <stddef.h>
#define NUMA64_MAX 16U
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
} numa64_item_t;
typedef struct {
    numa64_item_t items[NUMA64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} numa64_mgr_t;
/* NUMA node topology & accounting */
void numa64_init(numa64_mgr_t *m);
int  numa64_insert(numa64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  numa64_lookup(numa64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  numa64_update(numa64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  numa64_remove(numa64_mgr_t *m, uint64_t key);
int  numa64_mark_dirty(numa64_mgr_t *m, uint64_t key);
size_t numa64_flush_dirty(numa64_mgr_t *m);
size_t numa64_gc_oldest(numa64_mgr_t *m, size_t max_evict);
size_t numa64_active_count(const numa64_mgr_t *m);
int  numa64_validate(const numa64_mgr_t *m);
#endif
