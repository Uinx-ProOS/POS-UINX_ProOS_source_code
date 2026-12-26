#ifndef PROOS_BOOT2_MADT64_H
#define PROOS_BOOT2_MADT64_H
#include <stdint.h>
#include <stddef.h>
#define MADT64_MAX 32U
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
} madt64_item_t;
typedef struct {
    madt64_item_t items[MADT64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} madt64_mgr_t;
/* ACPI MADT LAPIC/IOAPIC table */
void madt64_init(madt64_mgr_t *m);
int  madt64_insert(madt64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  madt64_lookup(madt64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  madt64_update(madt64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  madt64_remove(madt64_mgr_t *m, uint64_t key);
int  madt64_mark_dirty(madt64_mgr_t *m, uint64_t key);
size_t madt64_flush_dirty(madt64_mgr_t *m);
size_t madt64_gc_oldest(madt64_mgr_t *m, size_t max_evict);
size_t madt64_active_count(const madt64_mgr_t *m);
int  madt64_validate(const madt64_mgr_t *m);
#endif
