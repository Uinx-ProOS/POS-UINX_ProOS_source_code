#ifndef PROOS_BOOT2_CMDLINE_KV64_H
#define PROOS_BOOT2_CMDLINE_KV64_H
#include <stdint.h>
#include <stddef.h>
#define CMDLINE_KV64_MAX 32U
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
} cmdline_kv64_item_t;
typedef struct {
    cmdline_kv64_item_t items[CMDLINE_KV64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} cmdline_kv64_mgr_t;
/* Kernel cmdline key-value store */
void cmdline_kv64_init(cmdline_kv64_mgr_t *m);
int  cmdline_kv64_insert(cmdline_kv64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  cmdline_kv64_lookup(cmdline_kv64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  cmdline_kv64_update(cmdline_kv64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  cmdline_kv64_remove(cmdline_kv64_mgr_t *m, uint64_t key);
int  cmdline_kv64_mark_dirty(cmdline_kv64_mgr_t *m, uint64_t key);
size_t cmdline_kv64_flush_dirty(cmdline_kv64_mgr_t *m);
size_t cmdline_kv64_gc_oldest(cmdline_kv64_mgr_t *m, size_t max_evict);
size_t cmdline_kv64_active_count(const cmdline_kv64_mgr_t *m);
int  cmdline_kv64_validate(const cmdline_kv64_mgr_t *m);
#endif
