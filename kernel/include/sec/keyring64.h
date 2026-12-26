#ifndef PROOS_SEC_KEYRING64_H
#define PROOS_SEC_KEYRING64_H
#include <stdint.h>
#include <stddef.h>
#define KEYRING64_MAX 64U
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
} keyring64_item_t;
typedef struct {
    keyring64_item_t items[KEYRING64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} keyring64_mgr_t;
/* In-kernel keyring with expiry */
void keyring64_init(keyring64_mgr_t *m);
int  keyring64_insert(keyring64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  keyring64_lookup(keyring64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  keyring64_update(keyring64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  keyring64_remove(keyring64_mgr_t *m, uint64_t key);
int  keyring64_mark_dirty(keyring64_mgr_t *m, uint64_t key);
size_t keyring64_flush_dirty(keyring64_mgr_t *m);
size_t keyring64_gc_oldest(keyring64_mgr_t *m, size_t max_evict);
size_t keyring64_active_count(const keyring64_mgr_t *m);
int  keyring64_validate(const keyring64_mgr_t *m);
#endif
