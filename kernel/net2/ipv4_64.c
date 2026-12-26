#include "net2/ipv4_64.h"
#include <string.h>

uint16_t ipv4_64_checksum(const uint8_t *data, uint32_t len) {
    uint32_t sum = 0;
    for (uint32_t i = 0; i + 1 < len; i += 2) {
        sum += (uint32_t)(((uint16_t)data[i] << 8) | data[i + 1]);
    }
    if (len & 1u) sum += (uint32_t)((uint16_t)data[len - 1] << 8);
    while (sum >> 16) sum = (sum & 0xFFFFu) + (sum >> 16);
    return (uint16_t)(~sum & 0xFFFFu);
}

uint32_t ipv4_64_make(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)c << 8) | (uint32_t)d;
}

int ipv4_64_cidr_match(uint32_t ip, uint32_t net, uint8_t prefix_len) {
    if (prefix_len == 0) return 1;
    if (prefix_len > 32) return 0;
    uint32_t mask = (prefix_len == 32) ? 0xFFFFFFFFu : (0xFFFFFFFFu << (32 - prefix_len));
    return (ip & mask) == (net & mask);
}

int ipv4_64_encode_hdr(uint8_t out[20], uint32_t src, uint32_t dst, uint8_t proto, uint16_t payload_len, uint8_t ttl) {
    if (!out) return -1;
    memset(out, 0, 20);
    uint16_t total = (uint16_t)(20u + payload_len);
    out[0] = 0x45u;
    out[2] = (uint8_t)(total >> 8);
    out[3] = (uint8_t)(total & 0xFFu);
    out[8] = ttl ? ttl : 64u;
    out[9] = proto;
    out[12] = (uint8_t)(src >> 24); out[13] = (uint8_t)(src >> 16);
    out[14] = (uint8_t)(src >> 8);  out[15] = (uint8_t)src;
    out[16] = (uint8_t)(dst >> 24); out[17] = (uint8_t)(dst >> 16);
    out[18] = (uint8_t)(dst >> 8);  out[19] = (uint8_t)dst;
    uint16_t csum = ipv4_64_checksum(out, 20);
    out[10] = (uint8_t)(csum >> 8);
    out[11] = (uint8_t)(csum & 0xFFu);
    return 20;
}
