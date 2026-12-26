#ifndef PROOS_IO_PCIE_ECAM64_H
#define PROOS_IO_PCIE_ECAM64_H
#include <stdint.h>
#include <stddef.h>
#define PCIE_ECAM64_MAX 64U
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
} pcie_ecam64_item_t;
typedef struct {
    pcie_ecam64_item_t items[PCIE_ECAM64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} pcie_ecam64_mgr_t;
/* PCIe ECAM config space cache */
void pcie_ecam64_init(pcie_ecam64_mgr_t *m);
int  pcie_ecam64_insert(pcie_ecam64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  pcie_ecam64_lookup(pcie_ecam64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  pcie_ecam64_update(pcie_ecam64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  pcie_ecam64_remove(pcie_ecam64_mgr_t *m, uint64_t key);
int  pcie_ecam64_mark_dirty(pcie_ecam64_mgr_t *m, uint64_t key);
size_t pcie_ecam64_flush_dirty(pcie_ecam64_mgr_t *m);
size_t pcie_ecam64_gc_oldest(pcie_ecam64_mgr_t *m, size_t max_evict);
size_t pcie_ecam64_active_count(const pcie_ecam64_mgr_t *m);
int  pcie_ecam64_validate(const pcie_ecam64_mgr_t *m);
#endif
