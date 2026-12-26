#ifndef PROOS_RT_PCRC64_H
#define PROOS_RT_PCRC64_H

#include <stdint.h>
#include <stddef.h>

uint64_t pcrc64_ecma(const uint8_t *data, size_t len);

#endif
