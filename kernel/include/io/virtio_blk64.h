#ifndef PROOS_IO_VIRTIO_BLK64_H
#define PROOS_IO_VIRTIO_BLK64_H
#include <stdint.h>
#include <stddef.h>
#define VIRTIO_BLK64_MAX 64U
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
} virtio_blk64_item_t;
typedef struct {
    virtio_blk64_item_t items[VIRTIO_BLK64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} virtio_blk64_mgr_t;
/* virtio-blk split virtqueue manager */
void virtio_blk64_init(virtio_blk64_mgr_t *m);
int  virtio_blk64_insert(virtio_blk64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  virtio_blk64_lookup(virtio_blk64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  virtio_blk64_update(virtio_blk64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  virtio_blk64_remove(virtio_blk64_mgr_t *m, uint64_t key);
int  virtio_blk64_mark_dirty(virtio_blk64_mgr_t *m, uint64_t key);
size_t virtio_blk64_flush_dirty(virtio_blk64_mgr_t *m);
size_t virtio_blk64_gc_oldest(virtio_blk64_mgr_t *m, size_t max_evict);
size_t virtio_blk64_active_count(const virtio_blk64_mgr_t *m);
int  virtio_blk64_validate(const virtio_blk64_mgr_t *m);
#endif
