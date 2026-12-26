#include "core/pmm64.h"
#include <string.h>

static int bit_get(const pmm64_t *m, uint32_t p) {
    return (m->bitmap[p >> 3] & (uint8_t)(1u << (p & 7u))) != 0;
}

static void bit_set(pmm64_t *m, uint32_t p) {
    m->bitmap[p >> 3] |= (uint8_t)(1u << (p & 7u));
}

static void bit_clr(pmm64_t *m, uint32_t p) {
    m->bitmap[p >> 3] &= (uint8_t)~(1u << (p & 7u));
}

int pmm64_init(pmm64_t *m, uint64_t base_addr, uint32_t total_pages) {
    if (!m || total_pages == 0 || total_pages > PMM64_MAX_PAGES) return -1;
    memset(m, 0, sizeof(*m));
    m->base_addr = base_addr & ~(PMM64_PAGE_SIZE - 1ULL);
    m->total_pages = total_pages;
    m->free_pages = total_pages;
    return 0;
}

void pmm64_reserve_range(pmm64_t *m, uint64_t addr, uint64_t len) {
    if (!m || len == 0) return;
    uint64_t start = addr & ~(PMM64_PAGE_SIZE - 1ULL);
    uint64_t end = (addr + len + PMM64_PAGE_SIZE - 1ULL) & ~(PMM64_PAGE_SIZE - 1ULL);
    for (uint64_t a = start; a < end; a += PMM64_PAGE_SIZE) {
        if (a < m->base_addr) continue;
        uint32_t idx = (uint32_t)((a - m->base_addr) / PMM64_PAGE_SIZE);
        if (idx >= m->total_pages) break;
        if (!bit_get(m, idx)) {
            bit_set(m, idx);
            m->refcnt[idx] = 1;
            m->free_pages--;
        }
    }
}

uint64_t pmm64_alloc_page(pmm64_t *m) {
    if (!m || m->free_pages == 0) return 0;
    for (uint32_t i = 0; i < m->total_pages; i++) {
        uint32_t idx = (m->last_idx + i) % m->total_pages;
        if (!bit_get(m, idx)) {
            bit_set(m, idx);
            m->refcnt[idx] = 1;
            m->free_pages--;
            m->last_idx = (idx + 1u) % m->total_pages;
            return m->base_addr + (uint64_t)idx * PMM64_PAGE_SIZE;
        }
    }
    return 0;
}

uint64_t pmm64_alloc_contig(pmm64_t *m, uint32_t count) {
    if (!m || count == 0 || count > m->free_pages) return 0;
    uint32_t run = 0;
    uint32_t start = 0;
    for (uint32_t i = 0; i < m->total_pages; i++) {
        if (!bit_get(m, i)) {
            if (run == 0) start = i;
            run++;
            if (run == count) {
                for (uint32_t j = 0; j < count; j++) {
                    bit_set(m, start + j);
                    m->refcnt[start + j] = 1;
                }
                m->free_pages -= count;
                return m->base_addr + (uint64_t)start * PMM64_PAGE_SIZE;
            }
        } else {
            run = 0;
        }
    }
    return 0;
}

void pmm64_ref(pmm64_t *m, uint64_t addr) {
    if (!m || addr < m->base_addr) return;
    uint32_t idx = (uint32_t)((addr - m->base_addr) / PMM64_PAGE_SIZE);
    if (idx < m->total_pages && bit_get(m, idx) && m->refcnt[idx] < 65535u) {
        m->refcnt[idx]++;
    }
}

int pmm64_free_page(pmm64_t *m, uint64_t addr) {
    if (!m || addr < m->base_addr || (addr & (PMM64_PAGE_SIZE - 1ULL)) != 0) return -1;
    uint32_t idx = (uint32_t)((addr - m->base_addr) / PMM64_PAGE_SIZE);
    if (idx >= m->total_pages || !bit_get(m, idx)) return -1;
    if (m->refcnt[idx] > 1) {
        m->refcnt[idx]--;
        return 0;
    }
    m->refcnt[idx] = 0;
    bit_clr(m, idx);
    m->free_pages++;
    return 0;
}

uint32_t pmm64_used_pages(const pmm64_t *m) {
    if (!m) return 0;
    return m->total_pages - m->free_pages;
}
