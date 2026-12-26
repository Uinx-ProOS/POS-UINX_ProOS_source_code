#ifndef PROOS_TC2_LINK_GC64_H
#define PROOS_TC2_LINK_GC64_H
#include <stdint.h>
#include <stddef.h>
#define LINK_GC64_MAX 64
typedef struct {
    uint64_t deps_mask;
    uint8_t  marked;
} link_gc_sec_t;
size_t link_gc64_mark_sweep(link_gc_sec_t *secs, size_t n, int entry_idx);
#endif
