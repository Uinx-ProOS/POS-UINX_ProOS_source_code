#ifndef PROOS_SEC_CAP64_H
#define PROOS_SEC_CAP64_H
#include <stdint.h>
#include <stddef.h>
#define CAP64_MAX 64U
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
} cap64_item_t;
typedef struct {
    cap64_item_t items[CAP64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} cap64_mgr_t;
/* POSIX capability bitmask table */
void cap64_init(cap64_mgr_t *m);
int  cap64_insert(cap64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  cap64_lookup(cap64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  cap64_update(cap64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  cap64_remove(cap64_mgr_t *m, uint64_t key);
int  cap64_mark_dirty(cap64_mgr_t *m, uint64_t key);
size_t cap64_flush_dirty(cap64_mgr_t *m);
size_t cap64_gc_oldest(cap64_mgr_t *m, size_t max_evict);
size_t cap64_active_count(const cap64_mgr_t *m);
int  cap64_validate(const cap64_mgr_t *m);
#endif
