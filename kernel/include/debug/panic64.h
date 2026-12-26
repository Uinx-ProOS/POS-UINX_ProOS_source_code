#ifndef PROOS_DEBUG_PANIC64_H
#define PROOS_DEBUG_PANIC64_H
#include <stdint.h>
#include <stddef.h>
#define PANIC64_MAX 32U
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
} panic64_item_t;
typedef struct {
    panic64_item_t items[PANIC64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} panic64_mgr_t;
/* Panic snapshot & register record */
void panic64_init(panic64_mgr_t *m);
int  panic64_insert(panic64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  panic64_lookup(panic64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  panic64_update(panic64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  panic64_remove(panic64_mgr_t *m, uint64_t key);
int  panic64_mark_dirty(panic64_mgr_t *m, uint64_t key);
size_t panic64_flush_dirty(panic64_mgr_t *m);
size_t panic64_gc_oldest(panic64_mgr_t *m, size_t max_evict);
size_t panic64_active_count(const panic64_mgr_t *m);
int  panic64_validate(const panic64_mgr_t *m);
#endif
