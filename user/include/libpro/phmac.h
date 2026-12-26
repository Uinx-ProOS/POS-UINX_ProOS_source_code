#ifndef PROOS_LIBPRO_PHMAC_H
#define PROOS_LIBPRO_PHMAC_H

#include <stdint.h>
#include <stddef.h>

void phmac_sha512(const uint8_t *key, size_t key_len, const uint8_t *msg, size_t msg_len, uint8_t out[64]);

#endif
