#ifndef _PROEL_PAGING64_H
#define _PROEL_PAGING64_H
#include <stdint.h>

#define PAGE_SIZE_4K   4096ULL
#define PAGE_SIZE_2M   (2ULL * 1024ULL * 1024ULL)

#define PTE_PRESENT    (1ULL << 0)
#define PTE_WRITABLE   (1ULL << 1)
#define PTE_USER       (1ULL << 2)
#define PTE_PWT        (1ULL << 3)
#define PTE_PCD        (1ULL << 4)
#define PTE_ACCESSED   (1ULL << 5)
#define PTE_DIRTY      (1ULL << 6)
#define PTE_HUGE       (1ULL << 7)
#define PTE_GLOBAL     (1ULL << 8)
#define PTE_NX         (1ULL << 63)
#define PTE_ADDR_MASK  0x000FFFFFFFFFF000ULL

void vmm64_init(void);
int  vmm64_map_page(uint64_t virt, uint64_t phys, uint64_t flags);
int  vmm64_unmap_page(uint64_t virt);
uint64_t vmm64_virt_to_phys(uint64_t virt);

#endif
