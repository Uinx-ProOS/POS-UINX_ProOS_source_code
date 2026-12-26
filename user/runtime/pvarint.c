#include "runtime/pvarint.h"

int pvarint_encode_u64(uint64_t val, uint8_t *out, size_t cap) {
    if (!out) return -1;
    size_t i = 0;
    do {
        if (i >= cap) return -1;
        uint8_t b = (uint8_t)(val & 0x7Fu);
        val >>= 7;
        if (val) b |= 0x80u;
        out[i++] = b;
    } while (val);
    return (int)i;
}

int pvarint_decode_u64(const uint8_t *in, size_t len, uint64_t *out_val) {
    if (!in || !out_val) return -1;
    uint64_t res = 0;
    unsigned shift = 0;
    for (size_t i = 0; i < len && shift < 64u; i++) {
        uint8_t b = in[i];
        res |= (uint64_t)(b & 0x7Fu) << shift;
        if (!(b & 0x80u)) { *out_val = res; return (int)(i + 1u); }
        shift += 7u;
    }
    return -1;
}
