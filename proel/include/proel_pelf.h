#ifndef _PROEL_PELF_H
#define _PROEL_PELF_H
#include <stdint.h>
#include <stddef.h>

#define PROEL_PELF_MAGIC 0x464C4550u /* "PELF" LE */
#define PROEL_PELF_REL   1u
#define PROEL_PELF_EXEC  2u
#define PROEL_PELF_SHLIB 3u
#define PROEL_PELF_KERN  4u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t type;
    uint32_t arch;      /* Strict 64-bit on Proel x86_64 */
    uint32_t entry;
    uint32_t code_off;
    uint32_t code_size;
    uint32_t sym_count;
} ProelPelfHeader;

typedef struct {
    char     name[32];
    uint32_t value;
    uint32_t flags;
} ProelPelfSym;

int proel_pelf_validate(const void *buf, size_t len, ProelPelfHeader *out);
#endif
