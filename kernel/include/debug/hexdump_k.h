#ifndef PROOS_DEBUG_HEXDUMP_K_H
#define PROOS_DEBUG_HEXDUMP_K_H
#include <stdint.h>
#include <stddef.h>
#define HEXDUMP_K_MAX 32U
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
} hexdump_k_item_t;
typedef struct {
    hexdump_k_item_t items[HEXDUMP_K_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} hexdump_k_mgr_t;
/* Kernel memory hex dumper state */
void hexdump_k_init(hexdump_k_mgr_t *m);
int  hexdump_k_insert(hexdump_k_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  hexdump_k_lookup(hexdump_k_mgr_t *m, uint64_t key, uint64_t *out_value);
int  hexdump_k_update(hexdump_k_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  hexdump_k_remove(hexdump_k_mgr_t *m, uint64_t key);
int  hexdump_k_mark_dirty(hexdump_k_mgr_t *m, uint64_t key);
size_t hexdump_k_flush_dirty(hexdump_k_mgr_t *m);
size_t hexdump_k_gc_oldest(hexdump_k_mgr_t *m, size_t max_evict);
size_t hexdump_k_active_count(const hexdump_k_mgr_t *m);
int  hexdump_k_validate(const hexdump_k_mgr_t *m);
#endif
