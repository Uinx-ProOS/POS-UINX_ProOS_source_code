#include "core/vmm64.h"
#include <string.h>

static int alloc_table(vmm64_space_t *s) {
    if (s->used_tables >= VMM_MAX_TABLES) return -1;
    int idx = s->used_tables++;
    memset(&s->tables[idx], 0, sizeof(vmm_table_t));
    return idx;
}

void vmm64_init(vmm64_space_t *s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
    s->pml4_idx = alloc_table(s);
}

static int ensure_next(vmm64_space_t *s, int cur_idx, uint32_t slot, uint64_t flags) {
    uint64_t ent = s->tables[cur_idx].entries[slot];
    if (ent & VMM_P) {
        return (int)((ent & VMM_ADDR_MASK) >> 12);
    }
    int nxt = alloc_table(s);
    if (nxt < 0) return -1;
    s->tables[cur_idx].entries[slot] = ((uint64_t)nxt << 12) | VMM_P | VMM_RW | (flags & VMM_USER);
    return nxt;
}

int vmm64_map(vmm64_space_t *s, uint64_t virt, uint64_t phys, uint64_t flags) {
    if (!s || s->pml4_idx < 0) return -1;
    uint32_t i4 = (uint32_t)((virt >> 39) & 0x1FFu);
    uint32_t i3 = (uint32_t)((virt >> 30) & 0x1FFu);
    uint32_t i2 = (uint32_t)((virt >> 21) & 0x1FFu);
    uint32_t i1 = (uint32_t)((virt >> 12) & 0x1FFu);

    int t3 = ensure_next(s, s->pml4_idx, i4, flags);
    if (t3 < 0) return -1;
    int t2 = ensure_next(s, t3, i3, flags);
    if (t2 < 0) return -1;
    int t1 = ensure_next(s, t2, i2, flags);
    if (t1 < 0) return -1;

    uint64_t old = s->tables[t1].entries[i1];
    s->tables[t1].entries[i1] = (phys & VMM_ADDR_MASK) | (flags | VMM_P);
    if (!(old & VMM_P)) s->mapped_pages++;
    return 0;
}

int vmm64_unmap(vmm64_space_t *s, uint64_t virt) {
    if (!s || s->pml4_idx < 0) return -1;
    uint32_t i4 = (uint32_t)((virt >> 39) & 0x1FFu);
    uint32_t i3 = (uint32_t)((virt >> 30) & 0x1FFu);
    uint32_t i2 = (uint32_t)((virt >> 21) & 0x1FFu);
    uint32_t i1 = (uint32_t)((virt >> 12) & 0x1FFu);

    uint64_t e4 = s->tables[s->pml4_idx].entries[i4];
    if (!(e4 & VMM_P)) return -1;
    int t3 = (int)((e4 & VMM_ADDR_MASK) >> 12);
    uint64_t e3 = s->tables[t3].entries[i3];
    if (!(e3 & VMM_P)) return -1;
    int t2 = (int)((e3 & VMM_ADDR_MASK) >> 12);
    uint64_t e2 = s->tables[t2].entries[i2];
    if (!(e2 & VMM_P)) return -1;
    int t1 = (int)((e2 & VMM_ADDR_MASK) >> 12);
    if (!(s->tables[t1].entries[i1] & VMM_P)) return -1;
    s->tables[t1].entries[i1] = 0;
    s->mapped_pages--;
    return 0;
}

int vmm64_translate(const vmm64_space_t *s, uint64_t virt, uint64_t *out_phys, uint64_t *out_flags) {
    if (!s || s->pml4_idx < 0) return -1;
    uint32_t i4 = (uint32_t)((virt >> 39) & 0x1FFu);
    uint32_t i3 = (uint32_t)((virt >> 30) & 0x1FFu);
    uint32_t i2 = (uint32_t)((virt >> 21) & 0x1FFu);
    uint32_t i1 = (uint32_t)((virt >> 12) & 0x1FFu);

    uint64_t e4 = s->tables[s->pml4_idx].entries[i4];
    if (!(e4 & VMM_P)) return -1;
    int t3 = (int)((e4 & VMM_ADDR_MASK) >> 12);
    uint64_t e3 = s->tables[t3].entries[i3];
    if (!(e3 & VMM_P)) return -1;
    int t2 = (int)((e3 & VMM_ADDR_MASK) >> 12);
    uint64_t e2 = s->tables[t2].entries[i2];
    if (!(e2 & VMM_P)) return -1;
    int t1 = (int)((e2 & VMM_ADDR_MASK) >> 12);
    uint64_t e1 = s->tables[t1].entries[i1];
    if (!(e1 & VMM_P)) return -1;

    if (out_phys) *out_phys = (e1 & VMM_ADDR_MASK) | (virt & 0xFFFULL);
    if (out_flags) *out_flags = e1 & ~VMM_ADDR_MASK;
    return 0;
}
