#ifndef PROOS_RT_PBASE32_H
#define PROOS_RT_PBASE32_H

#include <stdint.h>
#include <stddef.h>

int pbase32_encode(const uint8_t *in, size_t len, char *out, size_t cap);

#endif
