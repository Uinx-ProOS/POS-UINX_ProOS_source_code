#include "runtime/pcrc64.h"

uint64_t pcrc64_ecma(const uint8_t *data, size_t len) {
    const uint64_t poly = 0xC96C5795D7870F42ULL;
    uint64_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint64_t)data[i];
        for (int b = 0; b < 8; b++) {
            if (crc & 1ULL) crc = (crc >> 1) ^ poly;
            else crc >>= 1;
        }
    }
    return crc;
}
