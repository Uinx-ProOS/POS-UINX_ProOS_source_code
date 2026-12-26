#ifndef PROOS_PELF64_LINK_H
#define PROOS_PELF64_LINK_H

#include <stdint.h>

#define PELF_LINK_MAX_SYMS   128
#define PELF_LINK_MAX_RELOCS 256
#define PELF_LINK_CODE_MAX   65536u

typedef enum {
    PELF_R_ABS32 = 1,
    PELF_R_REL32 = 2,
    PELF_R_ABS64 = 3
} pelf_rtype_t;

typedef struct {
    char     name[48];
    uint64_t addr;
    int      defined;
    int      is_global;
} pelf_link_sym_t;

typedef struct {
    uint32_t     offset;
    pelf_rtype_t type;
    int64_t      addend;
    char         sym_name[48];
} pelf_link_reloc_t;

typedef struct {
    uint8_t           code[PELF_LINK_CODE_MAX];
    uint32_t          code_len;
    pelf_link_sym_t   syms[PELF_LINK_MAX_SYMS];
    int               nsyms;
    pelf_link_reloc_t relocs[PELF_LINK_MAX_RELOCS];
    int               nrelocs;
    uint64_t          base_addr;
} pelf_linker_t;

void pelf_link_init(pelf_linker_t *lk, uint64_t base_addr);
int  pelf_link_add_sym(pelf_linker_t *lk, const char *name, uint64_t offset, int is_global);
int  pelf_link_add_reloc(pelf_linker_t *lk, uint32_t offset, pelf_rtype_t type,
                         const char *sym_name, int64_t addend);
int  pelf_link_add_bytes(pelf_linker_t *lk, const void *bytes, uint32_t len, uint32_t *out_off);
int  pelf_link_resolve(pelf_linker_t *lk);

#endif
