#ifndef PROOS_RT_PVARINT_H
#define PROOS_RT_PVARINT_H

#include <stdint.h>
#include <stddef.h>

int pvarint_encode_u64(uint64_t val, uint8_t *out, size_t cap);
int pvarint_decode_u64(const uint8_t *in, size_t len, uint64_t *out_val);

#endif
