#include "adv/mmap64.h"
#include <string.h>

void mmap64_init(mmap64_t *m) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
}

int mmap64_add(mmap64_t *m, uint64_t start, uint64_t len, uint32_t prot, uint32_t flags) {
    if (!m || len == 0 || start + len < start) return -1;
    uint64_t end = start + len;
    for (int i = 0; i < MMAP64_MAX_VMAS; i++) {
        if (!m->vmas[i].used) continue;
        if (start < m->vmas[i].end && end > m->vmas[i].start) return -2; /* overlap */
    }
    for (int i = 0; i < MMAP64_MAX_VMAS; i++) {
        if (!m->vmas[i].used) {
            m->vmas[i].used = 1;
            m->vmas[i].start = start;
            m->vmas[i].end = end;
            m->vmas[i].prot = prot;
            m->vmas[i].flags = flags;
            m->count++;
            return 0;
        }
    }
    return -1;
}

int mmap64_remove(mmap64_t *m, uint64_t start) {
    if (!m) return -1;
    for (int i = 0; i < MMAP64_MAX_VMAS; i++) {
        if (m->vmas[i].used && m->vmas[i].start == start) {
            m->vmas[i].used = 0;
            m->count--;
            return 0;
        }
    }
    return -1;
}

const vma64_t *mmap64_find(const mmap64_t *m, uint64_t addr) {
    if (!m) return NULL;
    for (int i = 0; i < MMAP64_MAX_VMAS; i++) {
        if (m->vmas[i].used && addr >= m->vmas[i].start && addr < m->vmas[i].end) {
            return &m->vmas[i];
        }
    }
    return NULL;
}
