#include "net/udp.h"
#include "net/ipv4.h"

typedef struct {
    uint16_t    port;
    uint8_t     used;
    udp_rx_cb_t cb;
} udp_bind_t;

static udp_bind_t g_binds[UDP_MAX_BINDS];
static uint16_t g_next_ephemeral = 49152u;

void udp_init(void) {
    net_memset(g_binds, 0, (uint32_t)sizeof(g_binds));
    g_next_ephemeral = 49152u;
}

uint16_t udp_alloc_ephemeral(void) {
    uint16_t p = g_next_ephemeral++;
    if (g_next_ephemeral >= 65530u) g_next_ephemeral = 49152u;
    return p;
}

int udp_bind(uint16_t port, udp_rx_cb_t cb) {
    if (port == 0 || !cb) return -1;
    for (int i = 0; i < UDP_MAX_BINDS; i++) {
        if (g_binds[i].used && g_binds[i].port == port) {
            g_binds[i].cb = cb;
            return 0;
        }
    }
    for (int i = 0; i < UDP_MAX_BINDS; i++) {
        if (!g_binds[i].used) {
            g_binds[i].used = 1;
            g_binds[i].port = port;
            g_binds[i].cb = cb;
            return 0;
        }
    }
    return -2;
}

void udp_unbind(uint16_t port) {
    for (int i = 0; i < UDP_MAX_BINDS; i++) {
        if (g_binds[i].used && g_binds[i].port == port) {
            g_binds[i].used = 0;
            g_binds[i].port = 0;
            g_binds[i].cb = 0;
            return;
        }
    }
}

int udp_send(uint32_t dst_ip_ho, uint16_t src_port, uint16_t dst_port,
             const void *data, uint16_t len) {
    if (!data || (uint32_t)sizeof(udp_hdr_t) + len > 1472u) return -1;
    net_if_t *nif = net_if_route(dst_ip_ho);
    if (!nif) return -2;

    uint8_t buf[1472];
    udp_hdr_t *u = (udp_hdr_t *)buf;
    uint16_t tot = (uint16_t)(sizeof(udp_hdr_t) + len);
    u->src_port = net_htons(src_port);
    u->dst_port = net_htons(dst_port);
    u->length   = net_htons(tot);
    u->checksum = 0;
    net_memcpy(buf + sizeof(udp_hdr_t), data, len);

    uint16_t csum = net_pseudo_checksum(nif->ip_addr, dst_ip_ho, IP_PROTO_UDP, buf, tot);
    u->checksum = net_htons(csum ? csum : 0xFFFFu);
    return ipv4_send(dst_ip_ho, IP_PROTO_UDP, buf, tot);
}

void udp_rx(uint32_t src_ip_ho, uint32_t dst_ip_ho,
            const void *pkt, uint16_t len) {
    (void)dst_ip_ho;
    if (!pkt || len < sizeof(udp_hdr_t)) return;
    const uint8_t *bytes = (const uint8_t *)pkt;
    const udp_hdr_t *u = (const udp_hdr_t *)bytes;
    uint16_t ulen = net_ntohs(u->length);
    if (ulen < sizeof(udp_hdr_t) || ulen > len) return;

    uint16_t sport = net_ntohs(u->src_port);
    uint16_t dport = net_ntohs(u->dst_port);
    const uint8_t *payload = bytes + sizeof(udp_hdr_t);
    uint16_t plen = (uint16_t)(ulen - sizeof(udp_hdr_t));

    for (int i = 0; i < UDP_MAX_BINDS; i++) {
        if (g_binds[i].used && g_binds[i].port == dport && g_binds[i].cb) {
            g_binds[i].cb(src_ip_ho, sport, dport, payload, plen);
            return;
        }
    }
}
