#ifndef PROOS_LIBS_AVL64_H
#define PROOS_LIBS_AVL64_H
#include <stdint.h>
#include <stddef.h>
#define AVL64_MAX 128U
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
} avl64_item_t;
typedef struct {
    avl64_item_t items[AVL64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} avl64_mgr_t;
/* Height-balanced tree index */
void avl64_init(avl64_mgr_t *m);
int  avl64_insert(avl64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  avl64_lookup(avl64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  avl64_update(avl64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  avl64_remove(avl64_mgr_t *m, uint64_t key);
int  avl64_mark_dirty(avl64_mgr_t *m, uint64_t key);
size_t avl64_flush_dirty(avl64_mgr_t *m);
size_t avl64_gc_oldest(avl64_mgr_t *m, size_t max_evict);
size_t avl64_active_count(const avl64_mgr_t *m);
int  avl64_validate(const avl64_mgr_t *m);
#endif
