#include "runtime/pbase32.h"

int pbase32_encode(const uint8_t *in, size_t len, char *out, size_t cap) {
    static const char A[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    if (!in || !out) return -1;
    size_t i = 0, o = 0;
    while (i < len) {
        uint64_t buf = 0;
        size_t n = 0;
        for (size_t k = 0; k < 5 && i < len; k++, i++, n++) {
            buf = (buf << 8) | in[i];
        }
        buf <<= (5u - n) * 8u;
        size_t chars = (n * 8u + 4u) / 5u;
        if (o + 8u >= cap) return -1;
        for (size_t k = 0; k < 8u; k++) {
            if (k < chars) out[o++] = A[(buf >> (35u - k * 5u)) & 0x1Fu];
            else out[o++] = '=';
        }
    }
    if (o >= cap) return -1;
    out[o] = '\0';
    return (int)o;
}
