#include "net3/ws_frame.h"
#include <string.h>

int ws_encode_short(uint8_t *out, size_t cap, uint8_t opcode, int fin, const uint8_t *payload, uint8_t plen) {
    if (!out || plen > 125u || cap < (size_t)plen + 2u) return -1;
    out[0] = (uint8_t)((fin ? 0x80u : 0u) | (opcode & 0x0Fu));
    out[1] = plen;
    if (payload && plen) memcpy(out + 2, payload, plen);
    return (int)(plen + 2u);
}

int ws_decode_short(const uint8_t *in, size_t len, uint8_t *out_op, int *out_fin, const uint8_t **payload, uint8_t *plen) {
    if (!in || len < 2u) return -1;
    if (in[1] & 0x80u) return -2; /* masked frames not handled here */
    uint8_t pl = (uint8_t)(in[1] & 0x7Fu);
    if (pl > 125u || len < (size_t)pl + 2u) return -1;
    if (out_fin) *out_fin = (in[0] & 0x80u) != 0;
    if (out_op) *out_op = (uint8_t)(in[0] & 0x0Fu);
    if (payload) *payload = in + 2;
    if (plen) *plen = pl;
    return 0;
}
