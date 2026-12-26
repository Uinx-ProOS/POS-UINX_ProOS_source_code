#ifndef PROOS_MM2_VMA64_H
#define PROOS_MM2_VMA64_H
#include <stdint.h>
#include <stddef.h>
#define VMA64_MAX 64
#define VMA64_PROT_R 1U
#define VMA64_PROT_W 2U
#define VMA64_PROT_X 4U
typedef struct {
    uint64_t start;
    uint64_t end;
    uint32_t prot;
    uint32_t flags;
    uint8_t  active;
} vma64_entry_t;
typedef struct {
    vma64_entry_t items[VMA64_MAX];
    size_t count;
} vma64_space_t;
void vma64_init(vma64_space_t *s);
int  vma64_map(vma64_space_t *s, uint64_t start, uint64_t len, uint32_t prot, uint32_t flags);
int  vma64_unmap(vma64_space_t *s, uint64_t start, uint64_t len);
int  vma64_protect(vma64_space_t *s, uint64_t start, uint64_t len, uint32_t prot);
const vma64_entry_t *vma64_find(const vma64_space_t *s, uint64_t addr);
#endif
