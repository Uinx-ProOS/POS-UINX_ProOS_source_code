#include "wl_proto.h"
#include <string.h>

int wl_encode_hdr(uint8_t *out, size_t cap, uint32_t obj_id, uint16_t opcode, uint16_t payload_len) {
    if (!out || cap < 8u) return -1;
    uint16_t total = (uint16_t)(8u + payload_len);
    uint32_t word1 = ((uint32_t)total << 16) | (uint32_t)opcode;
    memcpy(out, &obj_id, 4);
    memcpy(out + 4, &word1, 4);
    return 8;
}

int wl_decode_hdr(const uint8_t *in, size_t len, wl_msg_hdr_t *out) {
    if (!in || len < 8u || !out) return -1;
    uint32_t word1 = 0;
    memcpy(&out->object_id, in, 4);
    memcpy(&word1, in + 4, 4);
    out->opcode = (uint16_t)(word1 & 0xFFFFu);
    out->size   = (uint16_t)((word1 >> 16) & 0xFFFFu);
    if (out->size < 8u) return -2;
    return 8;
}

int wl_encode_string(uint8_t *out, size_t cap, const char *str) {
    if (!out || !str) return -1;
    uint32_t slen = (uint32_t)strlen(str) + 1u;
    uint32_t padded = (slen + 3u) & ~3u;
    if (4u + padded > cap) return -2;
    memcpy(out, &slen, 4);
    memset(out + 4, 0, padded);
    memcpy(out + 4, str, slen);
    return (int)(4u + padded);
}

int wl_decode_string(const uint8_t *in, size_t len, char *out, size_t out_cap) {
    if (!in || len < 4u || !out || out_cap == 0) return -1;
    uint32_t slen = 0;
    memcpy(&slen, in, 4);
    uint32_t padded = (slen + 3u) & ~3u;
    if (4u + padded > len) return -2;
    size_t copy = (slen < out_cap) ? (size_t)slen : out_cap - 1u;
    if (copy > 0) memcpy(out, in + 4, copy);
    out[out_cap - 1u] = '\0';
    return (int)(4u + padded);
}
