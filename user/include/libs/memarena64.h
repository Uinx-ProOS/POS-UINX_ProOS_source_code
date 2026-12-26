#ifndef PROOS_LIBS_MEMARENA64_H
#define PROOS_LIBS_MEMARENA64_H
#include <stdint.h>
#include <stddef.h>
#define MEMARENA64_MAX 64U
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
} memarena64_item_t;
typedef struct {
    memarena64_item_t items[MEMARENA64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} memarena64_mgr_t;
/* Fast bump arena registry */
void memarena64_init(memarena64_mgr_t *m);
int  memarena64_insert(memarena64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  memarena64_lookup(memarena64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  memarena64_update(memarena64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  memarena64_remove(memarena64_mgr_t *m, uint64_t key);
int  memarena64_mark_dirty(memarena64_mgr_t *m, uint64_t key);
size_t memarena64_flush_dirty(memarena64_mgr_t *m);
size_t memarena64_gc_oldest(memarena64_mgr_t *m, size_t max_evict);
size_t memarena64_active_count(const memarena64_mgr_t *m);
int  memarena64_validate(const memarena64_mgr_t *m);
#endif
