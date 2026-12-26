#ifndef PROOS_SEC_PBKDF2_SHA256_H
#define PROOS_SEC_PBKDF2_SHA256_H
#include <stdint.h>
#include <stddef.h>
#define PBKDF2_SHA256_MAX 32U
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
} pbkdf2_sha256_item_t;
typedef struct {
    pbkdf2_sha256_item_t items[PBKDF2_SHA256_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} pbkdf2_sha256_mgr_t;
/* Key derivation job tracker */
void pbkdf2_sha256_init(pbkdf2_sha256_mgr_t *m);
int  pbkdf2_sha256_insert(pbkdf2_sha256_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  pbkdf2_sha256_lookup(pbkdf2_sha256_mgr_t *m, uint64_t key, uint64_t *out_value);
int  pbkdf2_sha256_update(pbkdf2_sha256_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  pbkdf2_sha256_remove(pbkdf2_sha256_mgr_t *m, uint64_t key);
int  pbkdf2_sha256_mark_dirty(pbkdf2_sha256_mgr_t *m, uint64_t key);
size_t pbkdf2_sha256_flush_dirty(pbkdf2_sha256_mgr_t *m);
size_t pbkdf2_sha256_gc_oldest(pbkdf2_sha256_mgr_t *m, size_t max_evict);
size_t pbkdf2_sha256_active_count(const pbkdf2_sha256_mgr_t *m);
int  pbkdf2_sha256_validate(const pbkdf2_sha256_mgr_t *m);
#endif
