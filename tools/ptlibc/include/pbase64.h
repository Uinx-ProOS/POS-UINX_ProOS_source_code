#ifndef _PTLIBC_PBASE64_H
#define _PTLIBC_PBASE64_H

#include <stdint.h>
#include <stddef.h>

size_t pbase64_encode(const uint8_t *in, size_t len, char *out, size_t out_sz);

#endif
