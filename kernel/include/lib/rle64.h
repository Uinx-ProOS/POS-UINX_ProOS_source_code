#ifndef PROOS_RLE64_H
#define PROOS_RLE64_H

#include <stdint.h>
#include <stddef.h>

size_t rle64_compress(const uint8_t *in, size_t len, uint8_t *out, size_t out_cap);
size_t rle64_decompress(const uint8_t *in, size_t len, uint8_t *out, size_t out_cap);

#endif
