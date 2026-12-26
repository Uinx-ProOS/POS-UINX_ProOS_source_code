#ifndef PROOS_VFS2_MOUNT64_H
#define PROOS_VFS2_MOUNT64_H
#include <stdint.h>
#include <stddef.h>
#define MOUNT64_MAX 32U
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
} mount64_item_t;
typedef struct {
    mount64_item_t items[MOUNT64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} mount64_mgr_t;
/* Mount table registry */
void mount64_init(mount64_mgr_t *m);
int  mount64_insert(mount64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  mount64_lookup(mount64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  mount64_update(mount64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  mount64_remove(mount64_mgr_t *m, uint64_t key);
int  mount64_mark_dirty(mount64_mgr_t *m, uint64_t key);
size_t mount64_flush_dirty(mount64_mgr_t *m);
size_t mount64_gc_oldest(mount64_mgr_t *m, size_t max_evict);
size_t mount64_active_count(const mount64_mgr_t *m);
int  mount64_validate(const mount64_mgr_t *m);
#endif
