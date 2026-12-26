#ifndef _PROEL_PELF64_H
#define _PROEL_PELF64_H
#include <stdint.h>

#define PELF_MAGIC_VAL  0x464C4550u
#define PELF_TYPE_REL   1u
#define PELF_TYPE_EXEC  2u
#define PELF_TYPE_SHLIB 3u
#define PELF_TYPE_KERN  4u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t type;
    uint32_t arch;       /* must be 64 for Proel x86_64 */
    uint32_t entry;
    uint32_t code_off;
    uint32_t code_size;
    uint32_t sym_count;
} PelfHeader64;

typedef struct {
    char     name[32];
    uint32_t value;
    uint32_t flags;
} PelfSym64;

int pelf64_validate(const void *buf, uint64_t len, PelfHeader64 *out);
int pelf64_find_sym(const void *buf, uint64_t len, const char *name, uint64_t *out_val);

#endif
