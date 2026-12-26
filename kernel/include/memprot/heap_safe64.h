#ifndef PROOS_MEMPROT_HEAP_SAFE64_H
#define PROOS_MEMPROT_HEAP_SAFE64_H
#include <stdint.h>
#include <stddef.h>
#define HEAP_SAFE_REDZONE 16
#define HEAP_SAFE_MAGIC_A 0x50524F4845415041ULL
#define HEAP_SAFE_MAGIC_F 0x4645454442414245ULL
typedef struct {
    uint64_t magic;
    size_t   size;
    uint32_t freed;
    uint32_t pad;
} heap_safe_hdr_t;
typedef struct {
    uint64_t allocs;
    uint64_t frees;
    uint64_t double_frees;
    uint64_t redzone_corrupts;
} heap_safe_stats_t;
void *heap_safe_alloc(size_t size, heap_safe_stats_t *st);
int   heap_safe_free(void *ptr, heap_safe_stats_t *st);
#endif
