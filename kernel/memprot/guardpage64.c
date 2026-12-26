#include "memprot/guardpage64.h"
#include <string.h>

void guardpage64_init(guardpage64_tbl_t *t) { memset(t, 0, sizeof(*t)); }

int guardpage64_add(guardpage64_tbl_t *t, uint64_t base, uint64_t size) {
    if (!t || size == 0 || base + size < base) return -1;
    for (size_t i = 0; i < GUARDPAGE64_MAX; i++) {
        if (!t->items[i].active) {
            t->items[i].base = base;
            t->items[i].size = size;
            t->items[i].active = 1;
            t->count++;
            return (int)i;
        }
    }
    return -1;
}

int guardpage64_check_fault(guardpage64_tbl_t *t, uint64_t addr) {
    if (!t) return 0;
    for (size_t i = 0; i < GUARDPAGE64_MAX; i++) {
        if (t->items[i].active && addr >= t->items[i].base &&
            addr < t->items[i].base + t->items[i].size) {
            t->traps++;
            return 1; /* Hit guard page! */
        }
    }
    return 0;
}
