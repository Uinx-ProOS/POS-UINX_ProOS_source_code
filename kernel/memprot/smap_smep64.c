#include "memprot/smap_smep64.h"

void smap_smep64_init(smap_smep64_t *st, int enable_smep, int enable_smap, int enable_umip) {
    st->cr4_mask = 0;
    if (enable_smep) st->cr4_mask |= CR4_SMEP;
    if (enable_smap) st->cr4_mask |= CR4_SMAP;
    if (enable_umip) st->cr4_mask |= CR4_UMIP;
    st->uaccess_depth = 0;
    st->violations = 0;
}

void smap_smep64_begin_uaccess(smap_smep64_t *st) { st->uaccess_depth++; }
void smap_smep64_end_uaccess(smap_smep64_t *st) {
    if (st->uaccess_depth > 0) st->uaccess_depth--;
}

int smap_smep64_check_user_read(smap_smep64_t *st) {
    if ((st->cr4_mask & CR4_SMAP) && st->uaccess_depth == 0) {
        st->violations++;
        return -1;
    }
    return 0;
}
