#ifndef PROOS_DEBUG_KASAN_LITE_H
#define PROOS_DEBUG_KASAN_LITE_H
#include <stdint.h>
#include <stddef.h>
#define KASAN_LITE_MAX 128U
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
} kasan_lite_item_t;
typedef struct {
    kasan_lite_item_t items[KASAN_LITE_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} kasan_lite_mgr_t;
/* Shadow memory bounds tracker */
void kasan_lite_init(kasan_lite_mgr_t *m);
int  kasan_lite_insert(kasan_lite_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  kasan_lite_lookup(kasan_lite_mgr_t *m, uint64_t key, uint64_t *out_value);
int  kasan_lite_update(kasan_lite_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  kasan_lite_remove(kasan_lite_mgr_t *m, uint64_t key);
int  kasan_lite_mark_dirty(kasan_lite_mgr_t *m, uint64_t key);
size_t kasan_lite_flush_dirty(kasan_lite_mgr_t *m);
size_t kasan_lite_gc_oldest(kasan_lite_mgr_t *m, size_t max_evict);
size_t kasan_lite_active_count(const kasan_lite_mgr_t *m);
int  kasan_lite_validate(const kasan_lite_mgr_t *m);
#endif
