#ifndef PROOS_BOOT2_INITRAMFS_CPIO_H
#define PROOS_BOOT2_INITRAMFS_CPIO_H
#include <stdint.h>
#include <stddef.h>
#define INITRAMFS_CPIO_MAX 64U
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
} initramfs_cpio_item_t;
typedef struct {
    initramfs_cpio_item_t items[INITRAMFS_CPIO_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} initramfs_cpio_mgr_t;
/* CPIO newc initramfs entry index */
void initramfs_cpio_init(initramfs_cpio_mgr_t *m);
int  initramfs_cpio_insert(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  initramfs_cpio_lookup(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t *out_value);
int  initramfs_cpio_update(initramfs_cpio_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  initramfs_cpio_remove(initramfs_cpio_mgr_t *m, uint64_t key);
int  initramfs_cpio_mark_dirty(initramfs_cpio_mgr_t *m, uint64_t key);
size_t initramfs_cpio_flush_dirty(initramfs_cpio_mgr_t *m);
size_t initramfs_cpio_gc_oldest(initramfs_cpio_mgr_t *m, size_t max_evict);
size_t initramfs_cpio_active_count(const initramfs_cpio_mgr_t *m);
int  initramfs_cpio_validate(const initramfs_cpio_mgr_t *m);
#endif
