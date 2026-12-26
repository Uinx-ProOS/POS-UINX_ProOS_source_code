#include "sysd/uuid64.h"
#include <stdio.h>

static uint64_t splitmix64(uint64_t *s) {
    uint64_t z = (*s += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

void uuid64_gen_v4(uuid64_t *u, uint64_t *rng_state) {
    if (!u || !rng_state) return;
    uint64_t a = splitmix64(rng_state);
    uint64_t b = splitmix64(rng_state);
    for (int i = 0; i < 8; i++) {
        u->b[i] = (uint8_t)(a >> (i * 8));
        u->b[8 + i] = (uint8_t)(b >> (i * 8));
    }
    u->b[6] = (uint8_t)((u->b[6] & 0x0Fu) | 0x40u); /* version 4 */
    u->b[8] = (uint8_t)((u->b[8] & 0x3Fu) | 0x80u); /* variant 1 */
}

void uuid64_format(const uuid64_t *u, char out[37]) {
    if (!u || !out) return;
    snprintf(out, 37,
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        u->b[0],u->b[1],u->b[2],u->b[3],u->b[4],u->b[5],u->b[6],u->b[7],
        u->b[8],u->b[9],u->b[10],u->b[11],u->b[12],u->b[13],u->b[14],u->b[15]);
}
