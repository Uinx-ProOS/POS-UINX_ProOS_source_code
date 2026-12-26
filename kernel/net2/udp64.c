#include "net2/udp64.h"
#include <string.h>

int udp64_encode(uint8_t *buf, uint32_t cap, uint16_t src_port, uint16_t dst_port, const uint8_t *payload, uint16_t plen) {
    uint32_t total = 8u + plen;
    if (!buf || cap < total) return -1;
    buf[0] = (uint8_t)(src_port >> 8); buf[1] = (uint8_t)src_port;
    buf[2] = (uint8_t)(dst_port >> 8); buf[3] = (uint8_t)dst_port;
    buf[4] = (uint8_t)(total >> 8);    buf[5] = (uint8_t)total;
    buf[6] = 0; buf[7] = 0;
    if (payload && plen) memcpy(buf + 8, payload, plen);
    return (int)total;
}

int udp64_decode(const uint8_t *buf, uint32_t len, uint16_t *src_port, uint16_t *dst_port, const uint8_t **payload, uint16_t *plen) {
    if (!buf || len < 8u) return -1;
    uint16_t total = (uint16_t)(((uint16_t)buf[4] << 8) | buf[5]);
    if (total < 8u || total > len) return -1;
    if (src_port) *src_port = (uint16_t)(((uint16_t)buf[0] << 8) | buf[1]);
    if (dst_port) *dst_port = (uint16_t)(((uint16_t)buf[2] << 8) | buf[3]);
    if (payload) *payload = buf + 8;
    if (plen) *plen = (uint16_t)(total - 8u);
    return 0;
}
