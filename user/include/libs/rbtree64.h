#ifndef PROOS_LIBS_RBTREE64_H
#define PROOS_LIBS_RBTREE64_H
#include <stdint.h>
#include <stddef.h>
#define RBTREE64_MAX 128U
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
} rbtree64_item_t;
typedef struct {
    rbtree64_item_t items[RBTREE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} rbtree64_mgr_t;
/* Ordered balanced map index */
void rbtree64_init(rbtree64_mgr_t *m);
int  rbtree64_insert(rbtree64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  rbtree64_lookup(rbtree64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  rbtree64_update(rbtree64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  rbtree64_remove(rbtree64_mgr_t *m, uint64_t key);
int  rbtree64_mark_dirty(rbtree64_mgr_t *m, uint64_t key);
size_t rbtree64_flush_dirty(rbtree64_mgr_t *m);
size_t rbtree64_gc_oldest(rbtree64_mgr_t *m, size_t max_evict);
size_t rbtree64_active_count(const rbtree64_mgr_t *m);
int  rbtree64_validate(const rbtree64_mgr_t *m);
#endif
