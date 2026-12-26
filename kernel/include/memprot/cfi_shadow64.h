#ifndef PROOS_MEMPROT_CFI_SHADOW64_H
#define PROOS_MEMPROT_CFI_SHADOW64_H
#include <stdint.h>
#include <stddef.h>
#define CFI_SHADOW64_DEPTH 256
typedef struct {
    uint64_t frames[CFI_SHADOW64_DEPTH];
    size_t   sp;
    uint64_t mismatches;
} cfi_shadow64_t;
void cfi_shadow64_init(cfi_shadow64_t *s);
int  cfi_shadow64_push(cfi_shadow64_t *s, uint64_t ret_addr);
int  cfi_shadow64_pop_check(cfi_shadow64_t *s, uint64_t actual_ret);
#endif
