#ifndef PROOS_SEC_ACL64_H
#define PROOS_SEC_ACL64_H
#include <stdint.h>
#include <stddef.h>
#define ACL64_MAX 64U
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
} acl64_item_t;
typedef struct {
    acl64_item_t items[ACL64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} acl64_mgr_t;
/* POSIX ACL entry store */
void acl64_init(acl64_mgr_t *m);
int  acl64_insert(acl64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  acl64_lookup(acl64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  acl64_update(acl64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  acl64_remove(acl64_mgr_t *m, uint64_t key);
int  acl64_mark_dirty(acl64_mgr_t *m, uint64_t key);
size_t acl64_flush_dirty(acl64_mgr_t *m);
size_t acl64_gc_oldest(acl64_mgr_t *m, size_t max_evict);
size_t acl64_active_count(const acl64_mgr_t *m);
int  acl64_validate(const acl64_mgr_t *m);
#endif
