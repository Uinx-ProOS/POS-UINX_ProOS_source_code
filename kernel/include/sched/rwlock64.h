#ifndef PROOS_SCHED_RWLOCK64_H
#define PROOS_SCHED_RWLOCK64_H
#include <stdint.h>
#include <stddef.h>
#define RWLOCK64_MAX 32U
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
} rwlock64_item_t;
typedef struct {
    rwlock64_item_t items[RWLOCK64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} rwlock64_mgr_t;
/* Reader-writer lock registry */
void rwlock64_init(rwlock64_mgr_t *m);
int  rwlock64_insert(rwlock64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  rwlock64_lookup(rwlock64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  rwlock64_update(rwlock64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  rwlock64_remove(rwlock64_mgr_t *m, uint64_t key);
int  rwlock64_mark_dirty(rwlock64_mgr_t *m, uint64_t key);
size_t rwlock64_flush_dirty(rwlock64_mgr_t *m);
size_t rwlock64_gc_oldest(rwlock64_mgr_t *m, size_t max_evict);
size_t rwlock64_active_count(const rwlock64_mgr_t *m);
int  rwlock64_validate(const rwlock64_mgr_t *m);
#endif
