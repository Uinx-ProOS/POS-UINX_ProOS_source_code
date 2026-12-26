#include "runtime/phex.h"

static int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

int phex_encode(const uint8_t *in, size_t len, char *out, size_t cap) {
    static const char H[] = "0123456789abcdef";
    if (!in || !out || cap < len * 2u + 1u) return -1;
    for (size_t i = 0; i < len; i++) {
        out[i * 2] = H[in[i] >> 4];
        out[i * 2 + 1] = H[in[i] & 0x0Fu];
    }
    out[len * 2] = '\0';
    return (int)(len * 2);
}

int phex_decode(const char *hex, uint8_t *out, size_t cap) {
    if (!hex || !out) return -1;
    size_t o = 0;
    while (hex[0] && hex[1]) {
        int hi = hexval(hex[0]), lo = hexval(hex[1]);
        if (hi < 0 || lo < 0 || o >= cap) return -1;
        out[o++] = (uint8_t)((hi << 4) | lo);
        hex += 2;
    }
    return (int)o;
}
