#include "memprot/cfi_shadow64.h"
#include <string.h>

void cfi_shadow64_init(cfi_shadow64_t *s) { memset(s, 0, sizeof(*s)); }

int cfi_shadow64_push(cfi_shadow64_t *s, uint64_t ret_addr) {
    if (!s || s->sp >= CFI_SHADOW64_DEPTH) return -1;
    s->frames[s->sp++] = ret_addr;
    return 0;
}

int cfi_shadow64_pop_check(cfi_shadow64_t *s, uint64_t actual_ret) {
    if (!s || s->sp == 0) return -1;
    uint64_t expected = s->frames[--s->sp];
    if (expected != actual_ret) {
        s->mismatches++;
        return -2;
    }
    return 0;
}
