#include "fs2/lz4_mini.h"

int lz4_mini_encode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap) {
    if (!src || !dst) return -1;
    size_t i = 0, o = 0;
    while (i < len) {
        size_t run = 1;
        while (i + run < len && src[i + run] == src[i] && run < 127u) run++;
        if (run >= 3u) {
            if (o + 2u > dst_cap) return -1;
            dst[o++] = (uint8_t)(0x80u | run);
            dst[o++] = src[i];
            i += run;
        } else {
            size_t lit = 0;
            size_t start = i;
            while (i < len && lit < 127u) {
                size_t r = 1;
                while (i + r < len && src[i + r] == src[i] && r < 3u) r++;
                if (r >= 3u) break;
                i++; lit++;
            }
            if (o + 1u + lit > dst_cap) return -1;
            dst[o++] = (uint8_t)lit;
            for (size_t k = 0; k < lit; k++) dst[o++] = src[start + k];
        }
    }
    return (int)o;
}

int lz4_mini_decode(const uint8_t *src, size_t len, uint8_t *dst, size_t dst_cap) {
    if (!src || !dst) return -1;
    size_t i = 0, o = 0;
    while (i < len) {
        uint8_t tag = src[i++];
        if (tag & 0x80u) {
            size_t run = tag & 0x7Fu;
            if (i >= len || o + run > dst_cap) return -1;
            uint8_t b = src[i++];
            for (size_t k = 0; k < run; k++) dst[o++] = b;
        } else {
            size_t lit = tag;
            if (i + lit > len || o + lit > dst_cap) return -1;
            for (size_t k = 0; k < lit; k++) dst[o++] = src[i++];
        }
    }
    return (int)o;
}
