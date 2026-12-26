#ifndef PROOS_SEC_HMAC_SHA256_H
#define PROOS_SEC_HMAC_SHA256_H
#include <stdint.h>
#include <stddef.h>
#define HMAC_SHA256_MAX 32U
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
} hmac_sha256_item_t;
typedef struct {
    hmac_sha256_item_t items[HMAC_SHA256_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} hmac_sha256_mgr_t;
/* HMAC key context table */
void hmac_sha256_init(hmac_sha256_mgr_t *m);
int  hmac_sha256_insert(hmac_sha256_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  hmac_sha256_lookup(hmac_sha256_mgr_t *m, uint64_t key, uint64_t *out_value);
int  hmac_sha256_update(hmac_sha256_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  hmac_sha256_remove(hmac_sha256_mgr_t *m, uint64_t key);
int  hmac_sha256_mark_dirty(hmac_sha256_mgr_t *m, uint64_t key);
size_t hmac_sha256_flush_dirty(hmac_sha256_mgr_t *m);
size_t hmac_sha256_gc_oldest(hmac_sha256_mgr_t *m, size_t max_evict);
size_t hmac_sha256_active_count(const hmac_sha256_mgr_t *m);
int  hmac_sha256_validate(const hmac_sha256_mgr_t *m);
#endif
