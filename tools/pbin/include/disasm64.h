#ifndef PROOS_DISASM64_H
#define PROOS_DISASM64_H

#include <stdint.h>
#include <stddef.h>

int disasm64_one(const uint8_t *code, size_t len, uint64_t addr, char *out, size_t out_sz);

#endif
