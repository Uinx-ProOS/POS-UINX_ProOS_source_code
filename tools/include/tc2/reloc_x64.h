#ifndef PROOS_TC2_RELOC_X64_H
#define PROOS_TC2_RELOC_X64_H
#include <stdint.h>
#include <stddef.h>
#define R_X86_64_NONE 0U
#define R_X86_64_64   1U
#define R_X86_64_PC32 2U
#define R_X86_64_32   10U
#define R_X86_64_32S  11U
int reloc_x64_apply(uint8_t *sec, size_t sec_sz, uint64_t sec_vaddr,
                    uint64_t offset, uint32_t type, uint64_t sym_val, int64_t addend);
#endif
