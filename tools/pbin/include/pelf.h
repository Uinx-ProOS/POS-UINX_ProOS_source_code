#ifndef PELF_H
#define PELF_H

#include <stdint.h>

#define PELF_MAGIC    0x464C4550u /* "PELF" little-endian */
#define PELF_NAME_MAX 32

enum {
    PELF_TYPE_REL    = 1,
    PELF_TYPE_EXEC   = 2,
    PELF_TYPE_SHARED = 3,
    PELF_TYPE_KERN   = 4
};

enum {
    PELF_RELOC_ABS32 = 1,
    PELF_RELOC_REL32 = 2,
    PELF_RELOC_ABS64 = 3
};

typedef struct {
    uint32_t magic;
    uint32_t version;   /* 1 = code+syms, 2 = code+syms+relocs */
    uint32_t type;
    uint32_t arch;
    uint32_t entry;
    uint32_t code_off;
    uint32_t code_size;
    uint32_t sym_count;
} PelfHeader;

typedef struct {
    char name[PELF_NAME_MAX];
    uint32_t value;
    uint32_t flags;     /* 0=local, 1=global, 2=undefined/extern */
} PelfSym;

typedef struct {
    uint32_t offset;    /* byte offset inside code section */
    uint32_t type;      /* PELF_RELOC_* */
    int32_t  addend;    /* signed addend */
    char     sym[PELF_NAME_MAX];
} PelfReloc;

#endif
