#include "x11_proto.h"
#include <string.h>

int x11_parse_handshake(const uint8_t *buf, size_t len, uint16_t *out_major, uint16_t *out_minor) {
    if (!buf || len < sizeof(x11_conn_req_t)) return -1;
    const x11_conn_req_t *r = (const x11_conn_req_t *)buf;
    if (r->byte_order != 'l' && r->byte_order != 'B') return -2;
    uint16_t maj = r->major_ver;
    uint16_t min = r->minor_ver;
    if (r->byte_order == 'B') {
        maj = (uint16_t)((maj >> 8) | (maj << 8));
        min = (uint16_t)((min >> 8) | (min << 8));
    }
    if (maj != 11u) return -3;
    if (out_major) *out_major = maj;
    if (out_minor) *out_minor = min;
    return 0;
}

int x11_build_handshake_ok(uint8_t *out, size_t out_cap, uint32_t root_win_id,
                           uint16_t screen_w, uint16_t screen_h) {
    if (!out || out_cap < 48u) return -1;
    memset(out, 0, 48u);
    out[0] = 1u; /* Success */
    uint16_t maj = 11u, min = 0u, add_words = 10u;
    memcpy(out + 2, &maj, 2);
    memcpy(out + 4, &min, 2);
    memcpy(out + 6, &add_words, 2);

    uint32_t release = 12000000u;
    uint32_t rid_base = 0x00400000u;
    uint32_t rid_mask = 0x001FFFFFu;
    memcpy(out + 8,  &release, 4);
    memcpy(out + 12, &rid_base, 4);
    memcpy(out + 16, &rid_mask, 4);
    out[28] = 1u; /* 1 screen */
    memcpy(out + 32, &root_win_id, 4);
    memcpy(out + 36, &screen_w, 2);
    memcpy(out + 38, &screen_h, 2);
    out[40] = 24u; /* root depth */
    return 48;
}
