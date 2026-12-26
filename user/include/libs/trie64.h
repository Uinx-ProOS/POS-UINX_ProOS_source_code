#ifndef PROOS_LIBS_TRIE64_H
#define PROOS_LIBS_TRIE64_H
#include <stdint.h>
#include <stddef.h>
#define TRIE64_MAX 128U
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
} trie64_item_t;
typedef struct {
    trie64_item_t items[TRIE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} trie64_mgr_t;
/* Prefix dictionary index */
void trie64_init(trie64_mgr_t *m);
int  trie64_insert(trie64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  trie64_lookup(trie64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  trie64_update(trie64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  trie64_remove(trie64_mgr_t *m, uint64_t key);
int  trie64_mark_dirty(trie64_mgr_t *m, uint64_t key);
size_t trie64_flush_dirty(trie64_mgr_t *m);
size_t trie64_gc_oldest(trie64_mgr_t *m, size_t max_evict);
size_t trie64_active_count(const trie64_mgr_t *m);
int  trie64_validate(const trie64_mgr_t *m);
#endif
