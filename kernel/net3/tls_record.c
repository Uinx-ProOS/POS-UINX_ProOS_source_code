#include "net3/tls_record.h"

int tls_rec_encode_hdr(uint8_t out[5], uint8_t ct, uint16_t ver, uint16_t len) {
    if (!out || len > 16384u) return -1;
    out[0] = ct;
    out[1] = (uint8_t)(ver >> 8);
    out[2] = (uint8_t)(ver & 0xFFu);
    out[3] = (uint8_t)(len >> 8);
    out[4] = (uint8_t)(len & 0xFFu);
    return 5;
}

int tls_rec_decode_hdr(const uint8_t in[5], tls_rec_hdr_t *out) {
    if (!in || !out) return -1;
    out->content_type = in[0];
    out->legacy_version = (uint16_t)(((uint16_t)in[1] << 8) | in[2]);
    out->length = (uint16_t)(((uint16_t)in[3] << 8) | in[4]);
    if (out->length > 16384u + 256u) return -1;
    return 0;
}
