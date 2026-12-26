#ifndef PROOS_NET3_DNS64_CODEC_H
#define PROOS_NET3_DNS64_CODEC_H

#include <stdint.h>
#include <stddef.h>

int dns64_encode_qname(const char *host, uint8_t *out, size_t cap);
int dns64_decode_qname(const uint8_t *buf, size_t len, size_t off, char *host, size_t cap);

#endif
