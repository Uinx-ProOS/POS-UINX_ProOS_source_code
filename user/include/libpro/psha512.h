#ifndef PROOS_LIBPRO_PSHA512_H
#define PROOS_LIBPRO_PSHA512_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t state[8];
    uint64_t total_len;
    uint8_t  buf[128];
    size_t   buf_len;
} psha512_ctx_t;

void psha512_init(psha512_ctx_t *ctx);
void psha512_update(psha512_ctx_t *ctx, const uint8_t *data, size_t len);
void psha512_final(psha512_ctx_t *ctx, uint8_t out[64]);
void psha512_hex(const uint8_t digest[64], char hex_out[129]);

#endif
