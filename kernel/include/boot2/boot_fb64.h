#ifndef PROOS_BOOT2_BOOT_FB64_H
#define PROOS_BOOT2_BOOT_FB64_H
#include <stdint.h>
#include <stddef.h>
#define BOOT_FB64_MAX 16U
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
} boot_fb64_item_t;
typedef struct {
    boot_fb64_item_t items[BOOT_FB64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} boot_fb64_mgr_t;
/* UEFI GOP framebuffer registry */
void boot_fb64_init(boot_fb64_mgr_t *m);
int  boot_fb64_insert(boot_fb64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  boot_fb64_lookup(boot_fb64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  boot_fb64_update(boot_fb64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  boot_fb64_remove(boot_fb64_mgr_t *m, uint64_t key);
int  boot_fb64_mark_dirty(boot_fb64_mgr_t *m, uint64_t key);
size_t boot_fb64_flush_dirty(boot_fb64_mgr_t *m);
size_t boot_fb64_gc_oldest(boot_fb64_mgr_t *m, size_t max_evict);
size_t boot_fb64_active_count(const boot_fb64_mgr_t *m);
int  boot_fb64_validate(const boot_fb64_mgr_t *m);
#endif
