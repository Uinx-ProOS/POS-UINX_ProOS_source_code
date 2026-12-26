#ifndef PELF_RELOC_EMIT_H
#define PELF_RELOC_EMIT_H
#include <stdint.h>
#include "pelf.h"

#define PAS_MAX_RELOCS 4096

void pelf_reloc_reset(void);
int  pelf_reloc_add(uint32_t offset, uint32_t type, int32_t addend, const char *sym);
uint32_t pelf_reloc_count(void);
int  pelf_write_v2_file(const char *path, uint32_t type, uint32_t arch,
                        uint32_t entry, const uint8_t *code, uint32_t code_size,
                        const PelfSym *syms, uint32_t sym_count);

#endif
