#include "core/gdt64.h"
#include <string.h>

void gdt64_set_gate(gdt64_table_t *g, int idx, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    if (!g || idx < 0 || idx >= GDT64_MAX_ENTRIES) return;
    gdt64_entry_t *e = &g->entries[idx];
    e->limit_low = (uint16_t)(limit & 0xFFFFu);
    e->base_low  = (uint16_t)(base & 0xFFFFu);
    e->base_mid  = (uint8_t)((base >> 16) & 0xFFu);
    e->access    = access;
    e->gran      = (uint8_t)(((limit >> 16) & 0x0Fu) | (gran & 0xF0u));
    e->base_high = (uint8_t)((base >> 24) & 0xFFu);
    if (idx + 1 > g->used) g->used = idx + 1;
}

void gdt64_set_tss(gdt64_table_t *g, int idx, uint64_t base, uint32_t limit) {
    if (!g || idx < 0 || idx + 1 >= GDT64_MAX_ENTRIES) return;
    gdt64_tss_entry_t t;
    memset(&t, 0, sizeof(t));
    t.length     = (uint16_t)(limit & 0xFFFFu);
    t.base_low   = (uint16_t)(base & 0xFFFFu);
    t.base_mid   = (uint8_t)((base >> 16) & 0xFFu);
    t.flags1     = 0x89u;
    t.flags2     = (uint8_t)((limit >> 16) & 0x0Fu);
    t.base_high  = (uint8_t)((base >> 24) & 0xFFu);
    t.base_upper = (uint32_t)(base >> 32);
    memcpy(&g->entries[idx], &t, sizeof(t));
    if (idx + 2 > g->used) g->used = idx + 2;
}

void gdt64_init(gdt64_table_t *g, uint64_t kernel_rsp0) {
    if (!g) return;
    memset(g, 0, sizeof(*g));
    gdt64_set_gate(g, 0, 0, 0, 0, 0);
    gdt64_set_gate(g, 1, 0, 0xFFFFFu, 0x9Au, 0xA0u);
    gdt64_set_gate(g, 2, 0, 0xFFFFFu, 0x92u, 0xC0u);
    gdt64_set_gate(g, 3, 0, 0xFFFFFu, 0xF2u, 0xC0u);
    gdt64_set_gate(g, 4, 0, 0xFFFFFu, 0xFAu, 0xA0u);
    g->tss.rsp[0] = kernel_rsp0;
    g->tss.iopb_offset = (uint16_t)sizeof(tss64_t);
    gdt64_set_tss(g, 5, (uint64_t)(uintptr_t)&g->tss, (uint32_t)(sizeof(tss64_t) - 1u));
    g->ptr.limit = (uint16_t)(sizeof(gdt64_entry_t) * (size_t)g->used - 1u);
    g->ptr.base  = (uint64_t)(uintptr_t)&g->entries[0];
}

void gdt64_set_ist(gdt64_table_t *g, int ist_idx, uint64_t stack_top) {
    if (!g || ist_idx < 1 || ist_idx > 7) return;
    g->tss.ist[ist_idx - 1] = stack_top;
}

uint64_t gdt64_entry_base(const gdt64_entry_t *e) {
    if (!e) return 0;
    return (uint64_t)e->base_low | ((uint64_t)e->base_mid << 16) | ((uint64_t)e->base_high << 24);
}

uint8_t gdt64_entry_dpl(const gdt64_entry_t *e) {
    if (!e) return 0;
    return (uint8_t)((e->access >> 5) & 0x3u);
}
