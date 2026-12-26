#include "memprot/aslr64.h"

static uint64_t xorshift64(uint64_t *s) {
    uint64_t x = *s ? *s : 0xA5A5A5A55A5A5A5AULL;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *s = x;
    return x;
}

int aslr64_is_canonical_user(uint64_t addr) {
    return addr >= 0x1000ULL && addr <= 0x00007FFFFFFFFFFFULL;
}

void aslr64_generate(aslr64_layout_t *l, uint64_t seed) {
    l->state = seed ^ 0x50524F41534C5236ULL;
    uint64_t r_pie   = (xorshift64(&l->state) & 0x0FFFFFFFULL) << 12;
    uint64_t r_heap  = (xorshift64(&l->state) & 0x00FFFFFFULL) << 12;
    uint64_t r_mmap  = (xorshift64(&l->state) & 0x0FFFFFFFULL) << 12;
    uint64_t r_stack = (xorshift64(&l->state) & 0x000FFFFFULL) << 12;
    l->pie_base  = 0x0000555550000000ULL + r_pie;
    l->heap_base = 0x0000555590000000ULL + r_heap;
    l->mmap_base = 0x00007F0000000000ULL + r_mmap;
    l->stack_top = 0x00007FFFFFFFE000ULL - r_stack;
}
