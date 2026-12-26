#include "net3/cidrv6.h"

int cidrv6_match(const ipv6_addr_t *ip, const ipv6_addr_t *net, uint8_t prefix_len) {
    if (!ip || !net || prefix_len > 128u) return 0;
    uint8_t full = (uint8_t)(prefix_len / 8u);
    uint8_t rem = (uint8_t)(prefix_len % 8u);
    for (uint8_t i = 0; i < full; i++) {
        if (ip->bytes[i] != net->bytes[i]) return 0;
    }
    if (rem) {
        uint8_t mask = (uint8_t)(0xFFu << (8u - rem));
        if ((ip->bytes[full] & mask) != (net->bytes[full] & mask)) return 0;
    }
    return 1;
}

int ipv6_is_loopback(const ipv6_addr_t *ip) {
    if (!ip) return 0;
    for (int i = 0; i < 15; i++) {
        if (ip->bytes[i] != 0) return 0;
    }
    return ip->bytes[15] == 1u;
}
