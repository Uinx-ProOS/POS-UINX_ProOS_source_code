#ifndef PROOS_IO_DMA64_H
#define PROOS_IO_DMA64_H
#include <stdint.h>
#include <stddef.h>
#define DMA64_MAX 64U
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
} dma64_item_t;
typedef struct {
    dma64_item_t items[DMA64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} dma64_mgr_t;
/* Scatter-gather DMA descriptor manager */
void dma64_init(dma64_mgr_t *m);
int  dma64_insert(dma64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  dma64_lookup(dma64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  dma64_update(dma64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  dma64_remove(dma64_mgr_t *m, uint64_t key);
int  dma64_mark_dirty(dma64_mgr_t *m, uint64_t key);
size_t dma64_flush_dirty(dma64_mgr_t *m);
size_t dma64_gc_oldest(dma64_mgr_t *m, size_t max_evict);
size_t dma64_active_count(const dma64_mgr_t *m);
int  dma64_validate(const dma64_mgr_t *m);
#endif
