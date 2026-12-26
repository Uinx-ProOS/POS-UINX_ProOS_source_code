#ifndef PROOS_CORE_KHEAP64_H
#define PROOS_CORE_KHEAP64_H

#include <stdint.h>
#include <stddef.h>

#define KHEAP64_MAGIC 0x4B483634u

typedef struct kheap_blk {
    uint32_t          magic;
    uint32_t          is_free;
    size_t            size;
    struct kheap_blk *next;
    struct kheap_blk *prev;
} kheap_blk_t;

typedef struct {
    uint8_t     *base;
    size_t       total;
    size_t       used_bytes;
    uint64_t     allocs;
    uint64_t     frees;
    kheap_blk_t *head;
} kheap64_t;

int   kheap64_init(kheap64_t *h, void *buf, size_t size);
void *kheap64_alloc(kheap64_t *h, size_t size);
int   kheap64_free(kheap64_t *h, void *ptr);
int   kheap64_check(const kheap64_t *h);

#endif
