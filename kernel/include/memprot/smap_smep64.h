#ifndef PROOS_MEMPROT_SMAP_SMEP64_H
#define PROOS_MEMPROT_SMAP_SMEP64_H
#include <stdint.h>
#define CR4_UMIP (1ULL << 11)
#define CR4_SMEP (1ULL << 20)
#define CR4_SMAP (1ULL << 21)
typedef struct {
    uint64_t cr4_mask;
    int      uaccess_depth;
    uint64_t violations;
} smap_smep64_t;
void smap_smep64_init(smap_smep64_t *st, int enable_smep, int enable_smap, int enable_umip);
void smap_smep64_begin_uaccess(smap_smep64_t *st);
void smap_smep64_end_uaccess(smap_smep64_t *st);
int  smap_smep64_check_user_read(smap_smep64_t *st);
#endif
