#ifndef PROOS_UTILS2_HEXDUMP_CORE_H
#define PROOS_UTILS2_HEXDUMP_CORE_H

#include <stdint.h>
#include <stddef.h>

int hexdump_format_line(uint64_t offset, const uint8_t *data, size_t len, char *out, size_t out_sz);

#endif
