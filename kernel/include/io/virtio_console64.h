#ifndef PROOS_IO_VIRTIO_CONSOLE64_H
#define PROOS_IO_VIRTIO_CONSOLE64_H
#include <stdint.h>
#include <stddef.h>
#define VIRTIO_CONSOLE64_MAX 32U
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
} virtio_console64_item_t;
typedef struct {
    virtio_console64_item_t items[VIRTIO_CONSOLE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} virtio_console64_mgr_t;
/* virtio-console multiport table */
void virtio_console64_init(virtio_console64_mgr_t *m);
int  virtio_console64_insert(virtio_console64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  virtio_console64_lookup(virtio_console64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  virtio_console64_update(virtio_console64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  virtio_console64_remove(virtio_console64_mgr_t *m, uint64_t key);
int  virtio_console64_mark_dirty(virtio_console64_mgr_t *m, uint64_t key);
size_t virtio_console64_flush_dirty(virtio_console64_mgr_t *m);
size_t virtio_console64_gc_oldest(virtio_console64_mgr_t *m, size_t max_evict);
size_t virtio_console64_active_count(const virtio_console64_mgr_t *m);
int  virtio_console64_validate(const virtio_console64_mgr_t *m);
#endif
