#ifndef PROOS_TC2_DWARF_LINE64_H
#define PROOS_TC2_DWARF_LINE64_H
#include <stdint.h>
#include <stddef.h>
#define DWARF_LINE64_MAX 128
typedef struct {
    uint64_t addr;
    uint32_t line;
    char     file[32];
} dwarf_line_entry_t;
typedef struct {
    dwarf_line_entry_t entries[DWARF_LINE64_MAX];
    size_t count;
} dwarf_line64_t;
void dwarf_line64_init(dwarf_line64_t *d);
int  dwarf_line64_add(dwarf_line64_t *d, uint64_t addr, const char *file, uint32_t line);
const dwarf_line_entry_t *dwarf_line64_lookup(const dwarf_line64_t *d, uint64_t addr);
#endif
