#include "../include/putf8.h"

int utf8_decode(const uint8_t *s, size_t len, uint32_t *out_cp) {
    if (!s || len == 0 || !out_cp) return 0;
    uint8_t b0 = s[0];
    if (b0 < 0x80u) { *out_cp = b0; return 1; }
    if ((b0 & 0xE0u) == 0xC0u && len >= 2) {
        *out_cp = ((uint32_t)(b0 & 0x1Fu) << 6) | (uint32_t)(s[1] & 0x3Fu);
        return 2;
    }
    if ((b0 & 0xF0u) == 0xE0u && len >= 3) {
        *out_cp = ((uint32_t)(b0 & 0x0Fu) << 12) | ((uint32_t)(s[1] & 0x3Fu) << 6) | (uint32_t)(s[2] & 0x3Fu);
        return 3;
    }
    if ((b0 & 0xF8u) == 0xF0u && len >= 4) {
        *out_cp = ((uint32_t)(b0 & 0x07u) << 18) | ((uint32_t)(s[1] & 0x3Fu) << 12)
                | ((uint32_t)(s[2] & 0x3Fu) << 6)  | (uint32_t)(s[3] & 0x3Fu);
        return 4;
    }
    *out_cp = 0xFFFDu;
    return 1;
}

int utf8_encode(uint32_t cp, uint8_t out[4]) {
    if (cp < 0x80u) { out[0] = (uint8_t)cp; return 1; }
    if (cp < 0x800u) {
        out[0] = (uint8_t)(0xC0u | (cp >> 6));
        out[1] = (uint8_t)(0x80u | (cp & 0x3Fu));
        return 2;
    }
    if (cp < 0x10000u) {
        out[0] = (uint8_t)(0xE0u | (cp >> 12));
        out[1] = (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
        out[2] = (uint8_t)(0x80u | (cp & 0x3Fu));
        return 3;
    }
    out[0] = (uint8_t)(0xF0u | (cp >> 18));
    out[1] = (uint8_t)(0x80u | ((cp >> 12) & 0x3Fu));
    out[2] = (uint8_t)(0x80u | ((cp >> 6) & 0x3Fu));
    out[3] = (uint8_t)(0x80u | (cp & 0x3Fu));
    return 4;
}
