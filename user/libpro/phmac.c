#include "libpro/phmac.h"
#include "libpro/psha512.h"
#include <string.h>

void phmac_sha512(const uint8_t *key, size_t key_len, const uint8_t *msg, size_t msg_len, uint8_t out[64]) {
    uint8_t kpad[128];
    memset(kpad, 0, sizeof(kpad));
    if (key_len > 128u) {
        psha512_ctx_t kc;
        psha512_init(&kc);
        psha512_update(&kc, key, key_len);
        psha512_final(&kc, kpad);
    } else if (key && key_len) {
        memcpy(kpad, key, key_len);
    }
    uint8_t ipad[128], opad[128];
    for (int i = 0; i < 128; i++) {
        ipad[i] = (uint8_t)(kpad[i] ^ 0x36u);
        opad[i] = (uint8_t)(kpad[i] ^ 0x5Cu);
    }
    uint8_t inner[64];
    psha512_ctx_t c;
    psha512_init(&c);
    psha512_update(&c, ipad, 128);
    if (msg && msg_len) psha512_update(&c, msg, msg_len);
    psha512_final(&c, inner);

    psha512_init(&c);
    psha512_update(&c, opad, 128);
    psha512_update(&c, inner, 64);
    psha512_final(&c, out);
}
