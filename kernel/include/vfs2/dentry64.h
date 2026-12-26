#ifndef PROOS_VFS2_DENTRY64_H
#define PROOS_VFS2_DENTRY64_H
#include <stdint.h>
#include <stddef.h>
#define DENTRY64_MAX 128U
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
} dentry64_item_t;
typedef struct {
    dentry64_item_t items[DENTRY64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} dentry64_mgr_t;
/* VFS dentry cache */
void dentry64_init(dentry64_mgr_t *m);
int  dentry64_insert(dentry64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  dentry64_lookup(dentry64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  dentry64_update(dentry64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  dentry64_remove(dentry64_mgr_t *m, uint64_t key);
int  dentry64_mark_dirty(dentry64_mgr_t *m, uint64_t key);
size_t dentry64_flush_dirty(dentry64_mgr_t *m);
size_t dentry64_gc_oldest(dentry64_mgr_t *m, size_t max_evict);
size_t dentry64_active_count(const dentry64_mgr_t *m);
int  dentry64_validate(const dentry64_mgr_t *m);
#endif
