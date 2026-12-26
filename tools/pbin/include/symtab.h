#ifndef SYMTAB_H
#define SYMTAB_H

#include <stdint.h>

#define MAX_LABELS 1024

void sym_reset(void);
void sym_add(const char *name, uint32_t addr);
int  sym_find(const char *name, uint32_t *out_addr);
int  sym_count(void);
int  sym_get(int idx, const char **out_name, uint32_t *out_addr);

#endif
