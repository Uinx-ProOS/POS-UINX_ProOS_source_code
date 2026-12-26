#ifndef PROOS_VFS2_XATTR64_H
#define PROOS_VFS2_XATTR64_H
#include <stdint.h>
#include <stddef.h>
#define XATTR64_MAX 64U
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
} xattr64_item_t;
typedef struct {
    xattr64_item_t items[XATTR64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} xattr64_mgr_t;
/* Extended attribute store */
void xattr64_init(xattr64_mgr_t *m);
int  xattr64_insert(xattr64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  xattr64_lookup(xattr64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  xattr64_update(xattr64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  xattr64_remove(xattr64_mgr_t *m, uint64_t key);
int  xattr64_mark_dirty(xattr64_mgr_t *m, uint64_t key);
size_t xattr64_flush_dirty(xattr64_mgr_t *m);
size_t xattr64_gc_oldest(xattr64_mgr_t *m, size_t max_evict);
size_t xattr64_active_count(const xattr64_mgr_t *m);
int  xattr64_validate(const xattr64_mgr_t *m);
#endif
