#ifndef PROOS_VFS2_FLOCK64_H
#define PROOS_VFS2_FLOCK64_H
#include <stdint.h>
#include <stddef.h>
#define FLOCK64_MAX 64U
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
} flock64_item_t;
typedef struct {
    flock64_item_t items[FLOCK64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} flock64_mgr_t;
/* POSIX advisory byte-range locks */
void flock64_init(flock64_mgr_t *m);
int  flock64_insert(flock64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  flock64_lookup(flock64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  flock64_update(flock64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  flock64_remove(flock64_mgr_t *m, uint64_t key);
int  flock64_mark_dirty(flock64_mgr_t *m, uint64_t key);
size_t flock64_flush_dirty(flock64_mgr_t *m);
size_t flock64_gc_oldest(flock64_mgr_t *m, size_t max_evict);
size_t flock64_active_count(const flock64_mgr_t *m);
int  flock64_validate(const flock64_mgr_t *m);
#endif
