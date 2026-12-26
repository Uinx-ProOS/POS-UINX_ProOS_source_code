#ifndef PROOS_SEC_AES128_H
#define PROOS_SEC_AES128_H
#include <stdint.h>
typedef struct {
    uint8_t round_keys[176];
} aes128_ctx_t;
void aes128_init(aes128_ctx_t *ctx, const uint8_t key[16]);
void aes128_encrypt_block(const aes128_ctx_t *ctx, const uint8_t in[16], uint8_t out[16]);
#endif
