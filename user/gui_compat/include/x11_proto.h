#ifndef PROOS_X11_PROTO_H
#define PROOS_X11_PROTO_H

#include <stdint.h>
#include <stddef.h>

#define X11_OP_CREATE_WINDOW   1u
#define X11_OP_DESTROY_WINDOW  4u
#define X11_OP_MAP_WINDOW      8u
#define X11_OP_UNMAP_WINDOW    10u
#define X11_OP_INTERN_ATOM     16u
#define X11_OP_CREATE_GC       55u
#define X11_OP_CHANGE_GC       56u
#define X11_OP_CLEAR_AREA      61u
#define X11_OP_POLY_FILL_RECT  70u
#define X11_OP_QUERY_EXT       98u

#define X11_EV_KEY_PRESS       2u
#define X11_EV_KEY_RELEASE     3u
#define X11_EV_BUTTON_PRESS    4u
#define X11_EV_BUTTON_RELEASE  5u
#define X11_EV_MOTION_NOTIFY   6u
#define X11_EV_EXPOSE          12u

typedef struct __attribute__((packed)) {
    uint8_t  byte_order; /* 'l' = LSB, 'B' = MSB */
    uint8_t  pad0;
    uint16_t major_ver;
    uint16_t minor_ver;
    uint16_t auth_name_len;
    uint16_t auth_data_len;
    uint16_t pad1;
} x11_conn_req_t;

typedef struct __attribute__((packed)) {
    uint8_t  opcode;
    uint8_t  data;
    uint16_t length_words; /* in 4-byte units */
} x11_req_hdr_t;

typedef struct __attribute__((packed)) {
    uint8_t  type; /* 1 = Reply, 0 = Error, >=2 = Event */
    uint8_t  data;
    uint16_t seq;
    uint32_t length_words;
    uint8_t  extra[24];
} x11_msg32_t;

typedef struct __attribute__((packed)) {
    int16_t  x;
    int16_t  y;
    uint16_t width;
    uint16_t height;
} x11_rect_t;

int x11_parse_handshake(const uint8_t *buf, size_t len, uint16_t *out_major, uint16_t *out_minor);
int x11_build_handshake_ok(uint8_t *out, size_t out_cap, uint32_t root_win_id,
                           uint16_t screen_w, uint16_t screen_h);

#endif
