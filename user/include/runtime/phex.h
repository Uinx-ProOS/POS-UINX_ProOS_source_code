#ifndef PROOS_RT_PHEX_H
#define PROOS_RT_PHEX_H

#include <stdint.h>
#include <stddef.h>

int phex_encode(const uint8_t *in, size_t len, char *out, size_t cap);
int phex_decode(const char *hex, uint8_t *out, size_t cap);

#endif
