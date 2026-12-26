#ifndef PROOS_VFS2_SYSFS64_H
#define PROOS_VFS2_SYSFS64_H
#include <stdint.h>
#include <stddef.h>
#define SYSFS64_MAX 64U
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
} sysfs64_item_t;
typedef struct {
    sysfs64_item_t items[SYSFS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} sysfs64_mgr_t;
/* Hierarchical /sys attribute tree */
void sysfs64_init(sysfs64_mgr_t *m);
int  sysfs64_insert(sysfs64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  sysfs64_lookup(sysfs64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  sysfs64_update(sysfs64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  sysfs64_remove(sysfs64_mgr_t *m, uint64_t key);
int  sysfs64_mark_dirty(sysfs64_mgr_t *m, uint64_t key);
size_t sysfs64_flush_dirty(sysfs64_mgr_t *m);
size_t sysfs64_gc_oldest(sysfs64_mgr_t *m, size_t max_evict);
size_t sysfs64_active_count(const sysfs64_mgr_t *m);
int  sysfs64_validate(const sysfs64_mgr_t *m);
#endif
