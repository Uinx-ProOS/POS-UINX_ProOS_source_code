#ifndef PAS_WRITERS_H
#define PAS_WRITERS_H

#include <stdint.h>
#include "target.h"

void write_pelf_file(const char *path, uint32_t type);
void write_elf_file(const char *path, int bits, int osabi);
void write_macho64_file(const char *path);
void write_pe64_file(const char *path);

#endif
