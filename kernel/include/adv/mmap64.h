#ifndef PROOS_ADV_MMAP64_H
#define PROOS_ADV_MMAP64_H

#include <stdint.h>

#define MMAP64_MAX_VMAS 32
#define PROT64_R 1u
#define PROT64_W 2u
#define PROT64_X 4u

typedef struct {
    int      used;
    uint64_t start;
    uint64_t end;
    uint32_t prot;
    uint32_t flags;
} vma64_t;

typedef struct {
    vma64_t vmas[MMAP64_MAX_VMAS];
    int     count;
} mmap64_t;

void mmap64_init(mmap64_t *m);
int  mmap64_add(mmap64_t *m, uint64_t start, uint64_t len, uint32_t prot, uint32_t flags);
int  mmap64_remove(mmap64_t *m, uint64_t start);
const vma64_t *mmap64_find(const mmap64_t *m, uint64_t addr);

#endif
