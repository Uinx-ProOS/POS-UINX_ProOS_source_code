#ifndef PROOS_CORE_VMM64_H
#define PROOS_CORE_VMM64_H

#include <stdint.h>

#define VMM_P      0x001ULL
#define VMM_RW     0x002ULL
#define VMM_USER   0x004ULL
#define VMM_NX     (1ULL << 63)
#define VMM_ADDR_MASK 0x000FFFFFFFFFF000ULL

#define VMM_MAX_TABLES 32

typedef struct {
    uint64_t entries[512];
} vmm_table_t;

typedef struct {
    vmm_table_t tables[VMM_MAX_TABLES];
    int         used_tables;
    int         pml4_idx;
    uint64_t    mapped_pages;
} vmm64_space_t;

void     vmm64_init(vmm64_space_t *s);
int      vmm64_map(vmm64_space_t *s, uint64_t virt, uint64_t phys, uint64_t flags);
int      vmm64_unmap(vmm64_space_t *s, uint64_t virt);
int      vmm64_translate(const vmm64_space_t *s, uint64_t virt, uint64_t *out_phys, uint64_t *out_flags);

#endif
