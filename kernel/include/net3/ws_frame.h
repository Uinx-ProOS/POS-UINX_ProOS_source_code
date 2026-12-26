#ifndef PROOS_NET3_WS_FRAME_H
#define PROOS_NET3_WS_FRAME_H

#include <stdint.h>
#include <stddef.h>

#define WS_OP_TEXT  0x1u
#define WS_OP_BIN   0x2u
#define WS_OP_CLOSE 0x8u
#define WS_OP_PING  0x9u
#define WS_OP_PONG  0xAu

int ws_encode_short(uint8_t *out, size_t cap, uint8_t opcode, int fin, const uint8_t *payload, uint8_t plen);
int ws_decode_short(const uint8_t *in, size_t len, uint8_t *out_op, int *out_fin, const uint8_t **payload, uint8_t *plen);

#endif
