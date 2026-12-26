#ifndef PROOS_MEMPROT_ASLR64_H
#define PROOS_MEMPROT_ASLR64_H
#include <stdint.h>
typedef struct {
    uint64_t state;
    uint64_t pie_base;
    uint64_t heap_base;
    uint64_t mmap_base;
    uint64_t stack_top;
} aslr64_layout_t;
void aslr64_generate(aslr64_layout_t *l, uint64_t seed);
int  aslr64_is_canonical_user(uint64_t addr);
#endif
