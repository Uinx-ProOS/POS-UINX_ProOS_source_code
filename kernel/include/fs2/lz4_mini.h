#ifndef PROOS_FS2_LZ4_MINI_H
#define PROOS_FS2_LZ4_MINI_H

#include <stdint.h>
#include <stddef.h>

/* Simple run-length/literal block codec (educational LZ-family helper) */
int lz4_mini_encode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap);
int lz4_mini_decode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap);

#endif
