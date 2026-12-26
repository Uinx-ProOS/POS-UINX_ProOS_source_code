#include "lib/rle64.h"

size_t rle64_compress(const uint8_t *in, size_t len, uint8_t *out, size_t out_cap) {
    size_t i = 0, o = 0;
    while (i < len && o + 2 <= out_cap) {
        uint8_t val = in[i];
        uint8_t run = 1;
        while (i + run < len && in[i + run] == val && run < 255u) run++;
        out[o++] = run;
        out[o++] = val;
        i += run;
    }
    return o;
}

size_t rle64_decompress(const uint8_t *in, size_t len, uint8_t *out, size_t out_cap) {
    size_t i = 0, o = 0;
    while (i + 2 <= len) {
        uint8_t run = in[i++];
        uint8_t val = in[i++];
        for (uint8_t k = 0; k < run && o < out_cap; k++) {
            out[o++] = val;
        }
    }
    return o;
}
