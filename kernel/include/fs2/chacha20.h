#ifndef PROOS_FS2_CHACHA20_H
#define PROOS_FS2_CHACHA20_H

#include <stdint.h>
#include <stddef.h>

void chacha20_xor(const uint8_t key[32], const uint8_t nonce[12], uint32_t counter,
                  const uint8_t *in, uint8_t *out, size_t len);

#endif
