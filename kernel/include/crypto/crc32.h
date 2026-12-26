#ifndef PROOS_CRC32_H
#define PROOS_CRC32_H

#include <stdint.h>
#include <stddef.h>

uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len);
uint32_t crc32_calc(const uint8_t *data, size_t len);

#endif
