#ifndef PROOS_BOOT2_KBOOT_INFO64_H
#define PROOS_BOOT2_KBOOT_INFO64_H
#include <stdint.h>
#include <stddef.h>
#define KBOOT_INFO64_MAX 16U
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
} kboot_info64_item_t;
typedef struct {
    kboot_info64_item_t items[KBOOT_INFO64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} kboot_info64_mgr_t;
/* Unified ProOS boot handoff table */
void kboot_info64_init(kboot_info64_mgr_t *m);
int  kboot_info64_insert(kboot_info64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  kboot_info64_lookup(kboot_info64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  kboot_info64_update(kboot_info64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  kboot_info64_remove(kboot_info64_mgr_t *m, uint64_t key);
int  kboot_info64_mark_dirty(kboot_info64_mgr_t *m, uint64_t key);
size_t kboot_info64_flush_dirty(kboot_info64_mgr_t *m);
size_t kboot_info64_gc_oldest(kboot_info64_mgr_t *m, size_t max_evict);
size_t kboot_info64_active_count(const kboot_info64_mgr_t *m);
int  kboot_info64_validate(const kboot_info64_mgr_t *m);
#endif
