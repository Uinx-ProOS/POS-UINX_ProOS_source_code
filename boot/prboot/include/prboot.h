#ifndef _PRBOOT_H
#define _PRBOOT_H
#include <stdint.h>
#include <stddef.h>

#define PRBOOT_MAGIC      0x50524254u /* "PRBT" LE */
#define PRBOOT_VERSION    "0.1.0-x64"
#define PELF_MAGIC_VAL    0x464C4550u /* "PELF" LE */
#define PELF_TYPE_KERN    4u

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t type;
    uint32_t arch;       /* must be 64 */
    uint32_t entry;
    uint32_t code_off;
    uint32_t code_size;
    uint32_t sym_count;
} PrbootPelfHdr;

typedef struct {
    uint32_t magic;      /* PRBOOT_MAGIC */
    uint32_t version;    /* 1 */
    uint64_t mem_bytes;  /* detected RAM bytes */
    uint64_t kernel_entry;
    uint64_t kernel_size;
    uint64_t cmdline_ptr;
} PrbootInfo64;

int prboot_prepare_kernel(const void *img, size_t len, uint64_t mem_bytes, PrbootInfo64 *out);
#endif
