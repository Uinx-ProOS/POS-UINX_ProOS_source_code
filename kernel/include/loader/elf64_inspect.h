#ifndef PROOS_ELF64_INSPECT_H
#define PROOS_ELF64_INSPECT_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t entry;
    uint16_t machine;
    uint16_t type;
    uint16_t phnum;
    uint16_t shnum;
} elf64_summary_t;

int elf64_inspect(const uint8_t *data, size_t len, elf64_summary_t *out);

#endif
