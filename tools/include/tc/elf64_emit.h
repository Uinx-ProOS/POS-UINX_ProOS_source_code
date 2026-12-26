#ifndef PROOS_TC_ELF64_EMIT_H
#define PROOS_TC_ELF64_EMIT_H

#include <stdint.h>

typedef struct __attribute__((packed)) {
    uint8_t  e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
} elf64_ehdr_min_t;

int elf64_emit_header(elf64_ehdr_min_t *h, uint16_t type, uint64_t entry);
int elf64_verify_magic(const elf64_ehdr_min_t *h);

#endif
