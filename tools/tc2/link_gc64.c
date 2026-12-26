#include "tc2/link_gc64.h"

static void mark(link_gc_sec_t *secs, size_t n, int idx) {
    if (idx < 0 || (size_t)idx >= n || secs[idx].marked) return;
    secs[idx].marked = 1;
    for (size_t i = 0; i < n && i < 64; i++) {
        if (secs[idx].deps_mask & (1ULL << i)) mark(secs, n, (int)i);
    }
}

size_t link_gc64_mark_sweep(link_gc_sec_t *secs, size_t n, int entry_idx) {
    for (size_t i = 0; i < n; i++) secs[i].marked = 0;
    mark(secs, n, entry_idx);
    size_t swept = 0;
    for (size_t i = 0; i < n; i++) if (!secs[i].marked) swept++;
    return swept;
}
