#ifndef PROOS_VFS2_INODE64_H
#define PROOS_VFS2_INODE64_H
#include <stdint.h>
#include <stddef.h>
#define INODE64_MAX 128U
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
} inode64_item_t;
typedef struct {
    inode64_item_t items[INODE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} inode64_mgr_t;
/* VFS inode table & refcount */
void inode64_init(inode64_mgr_t *m);
int  inode64_insert(inode64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  inode64_lookup(inode64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  inode64_update(inode64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  inode64_remove(inode64_mgr_t *m, uint64_t key);
int  inode64_mark_dirty(inode64_mgr_t *m, uint64_t key);
size_t inode64_flush_dirty(inode64_mgr_t *m);
size_t inode64_gc_oldest(inode64_mgr_t *m, size_t max_evict);
size_t inode64_active_count(const inode64_mgr_t *m);
int  inode64_validate(const inode64_mgr_t *m);
#endif
