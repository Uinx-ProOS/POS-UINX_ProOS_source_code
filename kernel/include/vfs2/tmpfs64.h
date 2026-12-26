#ifndef PROOS_VFS2_TMPFS64_H
#define PROOS_VFS2_TMPFS64_H
#include <stdint.h>
#include <stddef.h>
#define TMPFS64_MAX 64U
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
} tmpfs64_item_t;
typedef struct {
    tmpfs64_item_t items[TMPFS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} tmpfs64_mgr_t;
/* In-memory tmpfs node table */
void tmpfs64_init(tmpfs64_mgr_t *m);
int  tmpfs64_insert(tmpfs64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  tmpfs64_lookup(tmpfs64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  tmpfs64_update(tmpfs64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  tmpfs64_remove(tmpfs64_mgr_t *m, uint64_t key);
int  tmpfs64_mark_dirty(tmpfs64_mgr_t *m, uint64_t key);
size_t tmpfs64_flush_dirty(tmpfs64_mgr_t *m);
size_t tmpfs64_gc_oldest(tmpfs64_mgr_t *m, size_t max_evict);
size_t tmpfs64_active_count(const tmpfs64_mgr_t *m);
int  tmpfs64_validate(const tmpfs64_mgr_t *m);
#endif
