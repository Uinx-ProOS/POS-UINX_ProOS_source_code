#ifndef PROOS_WL_PROTO_H
#define PROOS_WL_PROTO_H

#include <stdint.h>
#include <stddef.h>

#define WL_DISPLAY_ID     1u
#define WL_OP_SYNC        0u
#define WL_OP_GET_REG     1u
#define WL_EV_GLOBAL      0u

typedef struct {
    uint32_t object_id;
    uint16_t opcode;
    uint16_t size;
} wl_msg_hdr_t;

int wl_encode_hdr(uint8_t *out, size_t cap, uint32_t obj_id, uint16_t opcode, uint16_t payload_len);
int wl_decode_hdr(const uint8_t *in, size_t len, wl_msg_hdr_t *out);
int wl_encode_string(uint8_t *out, size_t cap, const char *str);
int wl_decode_string(const uint8_t *in, size_t len, char *out, size_t out_cap);

#endif
