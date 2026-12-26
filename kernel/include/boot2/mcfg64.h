#ifndef PROOS_BOOT2_MCFG64_H
#define PROOS_BOOT2_MCFG64_H
#include <stdint.h>
#include <stddef.h>
#define MCFG64_MAX 16U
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
} mcfg64_item_t;
typedef struct {
    mcfg64_item_t items[MCFG64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} mcfg64_mgr_t;
/* ACPI MCFG PCIe segment table */
void mcfg64_init(mcfg64_mgr_t *m);
int  mcfg64_insert(mcfg64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  mcfg64_lookup(mcfg64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  mcfg64_update(mcfg64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  mcfg64_remove(mcfg64_mgr_t *m, uint64_t key);
int  mcfg64_mark_dirty(mcfg64_mgr_t *m, uint64_t key);
size_t mcfg64_flush_dirty(mcfg64_mgr_t *m);
size_t mcfg64_gc_oldest(mcfg64_mgr_t *m, size_t max_evict);
size_t mcfg64_active_count(const mcfg64_mgr_t *m);
int  mcfg64_validate(const mcfg64_mgr_t *m);
#endif
