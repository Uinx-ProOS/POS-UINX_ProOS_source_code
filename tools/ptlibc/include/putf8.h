#ifndef _PTLIBC_PUTF8_H
#define _PTLIBC_PUTF8_H

#include <stdint.h>
#include <stddef.h>

int utf8_decode(const uint8_t *s, size_t len, uint32_t *out_cp);
int utf8_encode(uint32_t cp, uint8_t out[4]);

#endif
