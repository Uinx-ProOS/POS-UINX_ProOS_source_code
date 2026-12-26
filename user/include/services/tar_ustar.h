#ifndef PROOS_SVC_TAR_USTAR_H
#define PROOS_SVC_TAR_USTAR_H
#include <stdint.h>
#include <stddef.h>
#define TAR_USTAR_MAX 64U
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
} tar_ustar_item_t;
typedef struct {
    tar_ustar_item_t items[TAR_USTAR_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} tar_ustar_mgr_t;
/* POSIX USTAR archive entry index */
void tar_ustar_init(tar_ustar_mgr_t *m);
int  tar_ustar_insert(tar_ustar_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  tar_ustar_lookup(tar_ustar_mgr_t *m, uint64_t key, uint64_t *out_value);
int  tar_ustar_update(tar_ustar_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  tar_ustar_remove(tar_ustar_mgr_t *m, uint64_t key);
int  tar_ustar_mark_dirty(tar_ustar_mgr_t *m, uint64_t key);
size_t tar_ustar_flush_dirty(tar_ustar_mgr_t *m);
size_t tar_ustar_gc_oldest(tar_ustar_mgr_t *m, size_t max_evict);
size_t tar_ustar_active_count(const tar_ustar_mgr_t *m);
int  tar_ustar_validate(const tar_ustar_mgr_t *m);
#endif
