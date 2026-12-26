#ifndef PROOS_TOOLS_PDIFF64_H
#define PROOS_TOOLS_PDIFF64_H
#include <stdint.h>
#include <stddef.h>
size_t pdiff64_byte_diffs(const uint8_t *a, size_t alen, const uint8_t *b, size_t blen);
#endif
