#ifndef PROOS_MEMPROT_WX_ENFORCE64_H
#define PROOS_MEMPROT_WX_ENFORCE64_H
#include <stdint.h>
#define PTE64_PRESENT  (1ULL << 0)
#define PTE64_WRITABLE (1ULL << 1)
#define PTE64_USER     (1ULL << 2)
#define PTE64_NX       (1ULL << 63)
typedef struct {
    uint64_t checked;
    uint64_t blocked;
    int      strict_wx;
} wx_policy64_t;
void     wx_init(wx_policy64_t *p, int strict_wx);
int      wx_check_pte(wx_policy64_t *p, uint64_t pte_flags);
uint64_t wx_sanitize_pte(uint64_t pte_flags, int prefer_exec);
#endif
