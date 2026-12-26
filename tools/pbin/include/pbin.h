#ifndef PBIN_H
#define PBIN_H

#include <stdint.h>
#include "pelf.h"

#define POB_MAGIC 0x31424F50u /* "POB1" legacy */
#define POB_NAME_MAX 32

typedef struct {
    uint32_t magic;
    uint32_t flags;
    uint32_t entry_off;
    uint32_t code_size;
    uint32_t sym_count;
} PobHeader;

typedef struct {
    char name[POB_NAME_MAX];
    uint32_t offset;
    uint32_t type;
} PobSym;

uint8_t *pbin_read_file(const char *path, uint32_t *out_size);
int      pbin_is_pelf(const uint8_t *buf, uint32_t size);
int      pbin_is_pob(const uint8_t *buf, uint32_t size);
const char *pelf_type_name(uint32_t t);
int      pbin_write_file(const char *path, const uint8_t *buf, uint32_t size);

#endif
