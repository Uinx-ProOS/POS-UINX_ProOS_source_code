#ifndef PROOS_SEC_GCM_GHASH_H
#define PROOS_SEC_GCM_GHASH_H
#include <stdint.h>
#include <stddef.h>
#define GCM_GHASH_MAX 32U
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
} gcm_ghash_item_t;
typedef struct {
    gcm_ghash_item_t items[GCM_GHASH_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} gcm_ghash_mgr_t;
/* GHASH authentication context */
void gcm_ghash_init(gcm_ghash_mgr_t *m);
int  gcm_ghash_insert(gcm_ghash_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  gcm_ghash_lookup(gcm_ghash_mgr_t *m, uint64_t key, uint64_t *out_value);
int  gcm_ghash_update(gcm_ghash_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  gcm_ghash_remove(gcm_ghash_mgr_t *m, uint64_t key);
int  gcm_ghash_mark_dirty(gcm_ghash_mgr_t *m, uint64_t key);
size_t gcm_ghash_flush_dirty(gcm_ghash_mgr_t *m);
size_t gcm_ghash_gc_oldest(gcm_ghash_mgr_t *m, size_t max_evict);
size_t gcm_ghash_active_count(const gcm_ghash_mgr_t *m);
int  gcm_ghash_validate(const gcm_ghash_mgr_t *m);
#endif
