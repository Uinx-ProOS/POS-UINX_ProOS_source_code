#include "tc2/prof_pass64.h"
#include <string.h>

void prof_pass64_init(prof_pass64_t *p) { memset(p, 0, sizeof(*p)); }

int prof_pass64_record(prof_pass64_t *p, const char *name, uint64_t ticks, uint64_t insts) {
    if (!p || p->count >= PROF_PASS64_MAX) return -1;
    prof_pass_entry_t *e = &p->items[p->count++];
    if (name) {
        size_t n = strlen(name);
        if (n > 23) n = 23;
        memcpy(e->name, name, n);
        e->name[n] = '\0';
    }
    e->ticks = ticks;
    e->insts = insts;
    return 0;
}

uint64_t prof_pass64_total_ticks(const prof_pass64_t *p) {
    uint64_t sum = 0;
    for (size_t i = 0; i < p->count; i++) sum += p->items[i].ticks;
    return sum;
}
