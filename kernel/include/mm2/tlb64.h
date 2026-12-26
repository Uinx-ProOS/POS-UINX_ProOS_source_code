#ifndef PROOS_MM2_TLB64_H
#define PROOS_MM2_TLB64_H
#include <stdint.h>
#include <stddef.h>
#define TLB64_MAX 64U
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
} tlb64_item_t;
typedef struct {
    tlb64_item_t items[TLB64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} tlb64_mgr_t;
/* TLB shootdown & ASID manager */
void tlb64_init(tlb64_mgr_t *m);
int  tlb64_insert(tlb64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  tlb64_lookup(tlb64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  tlb64_update(tlb64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  tlb64_remove(tlb64_mgr_t *m, uint64_t key);
int  tlb64_mark_dirty(tlb64_mgr_t *m, uint64_t key);
size_t tlb64_flush_dirty(tlb64_mgr_t *m);
size_t tlb64_gc_oldest(tlb64_mgr_t *m, size_t max_evict);
size_t tlb64_active_count(const tlb64_mgr_t *m);
int  tlb64_validate(const tlb64_mgr_t *m);
#endif
