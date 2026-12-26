#ifndef PROOS_IO_BLK_MQ64_H
#define PROOS_IO_BLK_MQ64_H
#include <stdint.h>
#include <stddef.h>
#define BLK_MQ64_MAX 64U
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
} blk_mq64_item_t;
typedef struct {
    blk_mq64_item_t items[BLK_MQ64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} blk_mq64_mgr_t;
/* Multi-queue block I/O request scheduler */
void blk_mq64_init(blk_mq64_mgr_t *m);
int  blk_mq64_insert(blk_mq64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  blk_mq64_lookup(blk_mq64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  blk_mq64_update(blk_mq64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  blk_mq64_remove(blk_mq64_mgr_t *m, uint64_t key);
int  blk_mq64_mark_dirty(blk_mq64_mgr_t *m, uint64_t key);
size_t blk_mq64_flush_dirty(blk_mq64_mgr_t *m);
size_t blk_mq64_gc_oldest(blk_mq64_mgr_t *m, size_t max_evict);
size_t blk_mq64_active_count(const blk_mq64_mgr_t *m);
int  blk_mq64_validate(const blk_mq64_mgr_t *m);
#endif
