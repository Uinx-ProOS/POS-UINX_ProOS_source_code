#ifndef PROOS_VFS2_DEVTMPFS64_H
#define PROOS_VFS2_DEVTMPFS64_H
#include <stdint.h>
#include <stddef.h>
#define DEVTMPFS64_MAX 64U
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
} devtmpfs64_item_t;
typedef struct {
    devtmpfs64_item_t items[DEVTMPFS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} devtmpfs64_mgr_t;
/* Dynamic /dev node registry */
void devtmpfs64_init(devtmpfs64_mgr_t *m);
int  devtmpfs64_insert(devtmpfs64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  devtmpfs64_lookup(devtmpfs64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  devtmpfs64_update(devtmpfs64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  devtmpfs64_remove(devtmpfs64_mgr_t *m, uint64_t key);
int  devtmpfs64_mark_dirty(devtmpfs64_mgr_t *m, uint64_t key);
size_t devtmpfs64_flush_dirty(devtmpfs64_mgr_t *m);
size_t devtmpfs64_gc_oldest(devtmpfs64_mgr_t *m, size_t max_evict);
size_t devtmpfs64_active_count(const devtmpfs64_mgr_t *m);
int  devtmpfs64_validate(const devtmpfs64_mgr_t *m);
#endif
