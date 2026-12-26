#include "mm2/vma64.h"
#include <string.h>

void vma64_init(vma64_space_t *s) {
    memset(s, 0, sizeof(*s));
}

static int overlaps(uint64_t a0, uint64_t a1, uint64_t b0, uint64_t b1) {
    return a0 < b1 && b0 < a1;
}

int vma64_map(vma64_space_t *s, uint64_t start, uint64_t len, uint32_t prot, uint32_t flags) {
    if (!s || len == 0 || start + len < start) return -1;
    uint64_t end = start + len;
    int slot = -1;
    for (size_t i = 0; i < VMA64_MAX; i++) {
        if (s->items[i].active) {
            if (overlaps(start, end, s->items[i].start, s->items[i].end)) return -2;
        } else if (slot < 0) {
            slot = (int)i;
        }
    }
    if (slot < 0) return -3;
    s->items[slot].start = start;
    s->items[slot].end = end;
    s->items[slot].prot = prot;
    s->items[slot].flags = flags;
    s->items[slot].active = 1;
    s->count++;
    return slot;
}

int vma64_unmap(vma64_space_t *s, uint64_t start, uint64_t len) {
    if (!s || len == 0) return -1;
    uint64_t end = start + len;
    int removed = 0;
    for (size_t i = 0; i < VMA64_MAX; i++) {
        if (!s->items[i].active) continue;
        if (s->items[i].start >= start && s->items[i].end <= end) {
            s->items[i].active = 0;
            if (s->count > 0) s->count--;
            removed++;
        } else if (s->items[i].start < start && s->items[i].end > end) {
            vma64_entry_t orig = s->items[i];
            s->items[i].end = start;
            vma64_map(s, end, orig.end - end, orig.prot, orig.flags);
            removed++;
        } else if (s->items[i].start < start && s->items[i].end > start) {
            s->items[i].end = start;
            removed++;
        } else if (s->items[i].start < end && s->items[i].end > end) {
            s->items[i].start = end;
            removed++;
        }
    }
    return removed > 0 ? 0 : -1;
}

int vma64_protect(vma64_space_t *s, uint64_t start, uint64_t len, uint32_t prot) {
    if (!s || len == 0) return -1;
    uint64_t end = start + len;
    int updated = 0;
    for (size_t i = 0; i < VMA64_MAX; i++) {
        if (s->items[i].active && overlaps(start, end, s->items[i].start, s->items[i].end)) {
            s->items[i].prot = prot;
            updated++;
        }
    }
    return updated > 0 ? 0 : -1;
}

const vma64_entry_t *vma64_find(const vma64_space_t *s, uint64_t addr) {
    if (!s) return NULL;
    for (size_t i = 0; i < VMA64_MAX; i++) {
        if (s->items[i].active && addr >= s->items[i].start && addr < s->items[i].end)
            return &s->items[i];
    }
    return NULL;
}
