#include "memprot/wx_enforce64.h"

void wx_init(wx_policy64_t *p, int strict_wx) {
    p->checked = 0;
    p->blocked = 0;
    p->strict_wx = strict_wx ? 1 : 0;
}

int wx_check_pte(wx_policy64_t *p, uint64_t pte_flags) {
    p->checked++;
    if (!p->strict_wx) return 0;
    int writable = (pte_flags & PTE64_WRITABLE) != 0;
    int executable = (pte_flags & PTE64_NX) == 0;
    if (writable && executable) {
        p->blocked++;
        return -1; /* W^X violation */
    }
    return 0;
}

uint64_t wx_sanitize_pte(uint64_t pte_flags, int prefer_exec) {
    if (prefer_exec) {
        return (pte_flags & ~PTE64_WRITABLE) & ~PTE64_NX;
    }
    return pte_flags | PTE64_NX;
}
