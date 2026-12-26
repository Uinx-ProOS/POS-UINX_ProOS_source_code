#ifndef PROOS_CORE_PMM64_H
#define PROOS_CORE_PMM64_H

#include <stdint.h>
#include <stddef.h>

#define PMM64_PAGE_SIZE 4096ULL
#define PMM64_MAX_PAGES 4096u

typedef struct {
    uint64_t base_addr;
    uint32_t total_pages;
    uint32_t free_pages;
    uint32_t last_idx;
    uint8_t  bitmap[PMM64_MAX_PAGES / 8u];
    uint16_t refcnt[PMM64_MAX_PAGES];
} pmm64_t;

int      pmm64_init(pmm64_t *m, uint64_t base_addr, uint32_t total_pages);
void     pmm64_reserve_range(pmm64_t *m, uint64_t addr, uint64_t len);
uint64_t pmm64_alloc_page(pmm64_t *m);
uint64_t pmm64_alloc_contig(pmm64_t *m, uint32_t count);
void     pmm64_ref(pmm64_t *m, uint64_t addr);
int      pmm64_free_page(pmm64_t *m, uint64_t addr);
uint32_t pmm64_used_pages(const pmm64_t *m);

#endif
