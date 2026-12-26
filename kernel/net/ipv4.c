#include "net/ipv4.h"
#include "net/eth.h"
#include "net/arp.h"
#include "net/icmp.h"
#include "net/udp.h"
#include "net/tcp.h"

static uint16_t g_ip_id = 1;

int ipv4_send(uint32_t dst_ip_ho, uint8_t proto, const void *payload, uint16_t len) {
    if (!payload || (uint32_t)IP_HDR_LEN + len > 1500u) return -1;
    net_if_t *nif = net_if_route(dst_ip_ho);
    if (!nif || !nif->up) return -2;

    uint8_t pkt[1500];
    ipv4_hdr_t *ih = (ipv4_hdr_t *)pkt;
    ih->ver_ihl    = 0x45u;
    ih->tos        = 0;
    ih->total_len  = net_htons((uint16_t)(IP_HDR_LEN + len));
    ih->id         = net_htons(g_ip_id++);
    ih->flags_frag = net_htons(0x4000u);
    ih->ttl        = 64u;
    ih->proto      = proto;
    ih->checksum   = 0;
    ih->src_ip     = net_htonl(nif->ip_addr);
    ih->dst_ip     = net_htonl(dst_ip_ho);
    ih->checksum   = net_htons(net_checksum(ih, IP_HDR_LEN));

    net_memcpy(pkt + IP_HDR_LEN, payload, len);

    if (nif->is_loopback || dst_ip_ho == nif->ip_addr) {
        return eth_send(nif, nif->mac, ETH_TYPE_IPV4, pkt, (uint16_t)(IP_HDR_LEN + len));
    }

    uint32_t next_hop = dst_ip_ho;
    if (nif->netmask && (dst_ip_ho & nif->netmask) != (nif->ip_addr & nif->netmask)) {
        next_hop = nif->gateway;
    }

    uint8_t dst_mac[6];
    if (arp_lookup(next_hop, dst_mac) != 0) {
        arp_send_request(nif, next_hop);
        return -3;
    }
    return eth_send(nif, dst_mac, ETH_TYPE_IPV4, pkt, (uint16_t)(IP_HDR_LEN + len));
}

void ipv4_rx(net_if_t *iface, const void *pkt, uint16_t len) {
    if (!iface || !pkt || len < IP_HDR_LEN) return;
    const uint8_t *bytes = (const uint8_t *)pkt;
    const ipv4_hdr_t *ih = (const ipv4_hdr_t *)bytes;

    uint8_t ver = (uint8_t)(ih->ver_ihl >> 4);
    uint8_t ihl = (uint8_t)((ih->ver_ihl & 0x0Fu) * 4u);
    if (ver != 4u || ihl < IP_HDR_LEN || ihl > len) return;

    uint16_t tot = net_ntohs(ih->total_len);
    if (tot < ihl || tot > len) return;

    if (net_checksum(bytes, ihl) != 0) {
        iface->rx_errors++;
        return;
    }

    uint32_t src_ip = net_ntohl(ih->src_ip);
    uint32_t dst_ip = net_ntohl(ih->dst_ip);
    if (dst_ip != iface->ip_addr && dst_ip != 0xFFFFFFFFu && !iface->is_loopback) {
        return;
    }

    const uint8_t *payload = bytes + ihl;
    uint16_t plen = (uint16_t)(tot - ihl);

    switch (ih->proto) {
        case IP_PROTO_ICMP: icmp_rx(iface, src_ip, dst_ip, payload, plen); break;
        case IP_PROTO_UDP:  udp_rx(src_ip, dst_ip, payload, plen); break;
        case IP_PROTO_TCP:  tcp_rx(src_ip, dst_ip, payload, plen); break;
        default: break;
    }
}
