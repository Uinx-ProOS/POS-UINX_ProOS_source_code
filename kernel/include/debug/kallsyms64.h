#ifndef PROOS_DEBUG_KALLSYMS64_H
#define PROOS_DEBUG_KALLSYMS64_H
#include <stdint.h>
#include <stddef.h>
#define KALLSYMS64_MAX 128U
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
} kallsyms64_item_t;
typedef struct {
    kallsyms64_item_t items[KALLSYMS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} kallsyms64_mgr_t;
/* Kernel symbol lookup table */
void kallsyms64_init(kallsyms64_mgr_t *m);
int  kallsyms64_insert(kallsyms64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  kallsyms64_lookup(kallsyms64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  kallsyms64_update(kallsyms64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  kallsyms64_remove(kallsyms64_mgr_t *m, uint64_t key);
int  kallsyms64_mark_dirty(kallsyms64_mgr_t *m, uint64_t key);
size_t kallsyms64_flush_dirty(kallsyms64_mgr_t *m);
size_t kallsyms64_gc_oldest(kallsyms64_mgr_t *m, size_t max_evict);
size_t kallsyms64_active_count(const kallsyms64_mgr_t *m);
int  kallsyms64_validate(const kallsyms64_mgr_t *m);
#endif
