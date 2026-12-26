#include "tc2/dwarf_line64.h"
#include <string.h>

void dwarf_line64_init(dwarf_line64_t *d) { memset(d, 0, sizeof(*d)); }

int dwarf_line64_add(dwarf_line64_t *d, uint64_t addr, const char *file, uint32_t line) {
    if (!d || d->count >= DWARF_LINE64_MAX) return -1;
    dwarf_line_entry_t *e = &d->entries[d->count++];
    e->addr = addr;
    e->line = line;
    if (file) {
        size_t n = strlen(file);
        if (n > 31) n = 31;
        memcpy(e->file, file, n);
        e->file[n] = '\0';
    }
    return 0;
}

const dwarf_line_entry_t *dwarf_line64_lookup(const dwarf_line64_t *d, uint64_t addr) {
    const dwarf_line_entry_t *best = NULL;
    for (size_t i = 0; i < d->count; i++) {
        if (d->entries[i].addr <= addr && (!best || d->entries[i].addr >= best->addr))
            best = &d->entries[i];
    }
    return best;
}
