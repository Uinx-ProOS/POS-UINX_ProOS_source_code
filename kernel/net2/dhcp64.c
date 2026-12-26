#include "net2/dhcp64.h"
#include <string.h>

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

int dhcp64_encode_discover_opts(uint8_t *buf, uint32_t cap) {
    if (!buf || cap < 8u) return -1;
    buf[0] = 99; buf[1] = 130; buf[2] = 83; buf[3] = 99; /* magic cookie */
    buf[4] = DHCP_OPT_TYPE;
    buf[5] = 1;
    buf[6] = 1; /* DHCPDISCOVER */
    buf[7] = DHCP_OPT_END;
    return 8;
}

int dhcp64_parse_opts(const uint8_t *buf, uint32_t len, dhcp64_opts_t *out) {
    if (!buf || !out || len < 4u) return -1;
    if (buf[0] != 99 || buf[1] != 130 || buf[2] != 83 || buf[3] != 99) return -1;
    memset(out, 0, sizeof(*out));
    uint32_t i = 4;
    while (i < len) {
        uint8_t code = buf[i++];
        if (code == DHCP_OPT_END) break;
        if (code == 0) continue;
        if (i >= len) return -1;
        uint8_t olen = buf[i++];
        if (i + olen > len) return -1;
        if (code == DHCP_OPT_TYPE && olen == 1) out->msg_type = buf[i];
        else if (code == DHCP_OPT_SUBNET && olen == 4) out->subnet_mask = be32(buf + i);
        else if (code == DHCP_OPT_ROUTER && olen == 4) out->router_ip = be32(buf + i);
        else if (code == DHCP_OPT_LEASE && olen == 4) out->lease_secs = be32(buf + i);
        i += olen;
    }
    return 0;
}
