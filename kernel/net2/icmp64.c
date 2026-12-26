#include "net2/icmp64.h"
#include "net2/ipv4_64.h"
#include <string.h>

int icmp64_build_echo(uint8_t *buf, uint32_t cap, uint8_t type, uint16_t id, uint16_t seq, const uint8_t *data, uint32_t len) {
    if (!buf || cap < 8u + len) return -1;
    buf[0] = type;
    buf[1] = 0;
    buf[2] = 0; buf[3] = 0;
    buf[4] = (uint8_t)(id >> 8); buf[5] = (uint8_t)id;
    buf[6] = (uint8_t)(seq >> 8); buf[7] = (uint8_t)seq;
    if (data && len) memcpy(buf + 8, data, len);
    uint16_t csum = ipv4_64_checksum(buf, 8u + len);
    buf[2] = (uint8_t)(csum >> 8);
    buf[3] = (uint8_t)csum;
    return (int)(8u + len);
}

int icmp64_verify(const uint8_t *buf, uint32_t len, uint8_t *out_type, uint16_t *out_seq) {
    if (!buf || len < 8u) return -1;
    if (ipv4_64_checksum(buf, len) != 0) return -1;
    if (out_type) *out_type = buf[0];
    if (out_seq) *out_seq = (uint16_t)(((uint16_t)buf[6] << 8) | buf[7]);
    return 0;
}
