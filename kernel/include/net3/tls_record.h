#ifndef PROOS_NET3_TLS_RECORD_H
#define PROOS_NET3_TLS_RECORD_H

#include <stdint.h>

#define TLS_REC_HDR_LEN 5u
#define TLS_CT_HANDSHAKE 22u
#define TLS_CT_APPDATA   23u

typedef struct {
    uint8_t  content_type;
    uint16_t legacy_version;
    uint16_t length;
} tls_rec_hdr_t;

int tls_rec_encode_hdr(uint8_t out[5], uint8_t ct, uint16_t ver, uint16_t len);
int tls_rec_decode_hdr(const uint8_t in[5], tls_rec_hdr_t *out);

#endif
