#include "net/arp.h"
#include "net/eth.h"

static arp_entry_t g_cache[ARP_CACHE_SIZE];
static const uint8_t BCAST_MAC[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};

void arp_init(void) {
    net_memset(g_cache, 0, (uint32_t)sizeof(g_cache));
}

void arp_insert(uint32_t ip_ho, const uint8_t mac[6], uint8_t is_static) {
    if (!mac || ip_ho == 0) return;
    int free_idx = -1;
    int oldest_idx = 0;
    uint32_t max_age = 0;

    for (int i = 0; i < ARP_CACHE_SIZE; i++) {
        if (g_cache[i].valid && g_cache[i].ip_ho == ip_ho) {
            net_memcpy(g_cache[i].mac, mac, 6);
            g_cache[i].age_ticks = 0;
            g_cache[i].is_static = is_static;
            return;
        }
        if (!g_cache[i].valid && free_idx < 0) free_idx = i;
        if (g_cache[i].valid && !g_cache[i].is_static && g_cache[i].age_ticks >= max_age) {
            max_age = g_cache[i].age_ticks;
            oldest_idx = i;
        }
    }
    int idx = (free_idx >= 0) ? free_idx : oldest_idx;
    g_cache[idx].ip_ho = ip_ho;
    net_memcpy(g_cache[idx].mac, mac, 6);
    g_cache[idx].age_ticks = 0;
    g_cache[idx].valid = 1;
    g_cache[idx].is_static = is_static;
}

int arp_lookup(uint32_t ip_ho, uint8_t out_mac[6]) {
    if (!out_mac) return -1;
    for (int i = 0; i < ARP_CACHE_SIZE; i++) {
        if (g_cache[i].valid && g_cache[i].ip_ho == ip_ho) {
            net_memcpy(out_mac, g_cache[i].mac, 6);
            return 0;
        }
    }
    return -1;
}

int arp_send_request(net_if_t *iface, uint32_t target_ip_ho) {
    if (!iface) return -1;
    arp_pkt_t p;
    p.htype = net_htons(1u);
    p.ptype = net_htons(ETH_TYPE_IPV4);
    p.hlen  = 6u;
    p.plen  = 4u;
    p.op    = net_htons(ARP_OP_REQUEST);
    net_memcpy(p.sha, iface->mac, 6);
    p.spa   = net_htonl(iface->ip_addr);
    net_memset(p.tha, 0, 6);
    p.tpa   = net_htonl(target_ip_ho);
    return eth_send(iface, BCAST_MAC, ETH_TYPE_ARP, &p, (uint16_t)sizeof(p));
}

void arp_rx(net_if_t *iface, const void *pkt, uint16_t len) {
    if (!iface || !pkt || len < sizeof(arp_pkt_t)) return;
    const arp_pkt_t *a = (const arp_pkt_t *)pkt;
    if (net_ntohs(a->htype) != 1u || net_ntohs(a->ptype) != ETH_TYPE_IPV4) return;

    uint32_t spa = net_ntohl(a->spa);
    uint32_t tpa = net_ntohl(a->tpa);
    arp_insert(spa, a->sha, 0);

    if (net_ntohs(a->op) == ARP_OP_REQUEST && tpa == iface->ip_addr) {
        arp_pkt_t reply;
        reply.htype = net_htons(1u);
        reply.ptype = net_htons(ETH_TYPE_IPV4);
        reply.hlen  = 6u;
        reply.plen  = 4u;
        reply.op    = net_htons(ARP_OP_REPLY);
        net_memcpy(reply.sha, iface->mac, 6);
        reply.spa   = net_htonl(iface->ip_addr);
        net_memcpy(reply.tha, a->sha, 6);
        reply.tpa   = a->spa;
        eth_send(iface, a->sha, ETH_TYPE_ARP, &reply, (uint16_t)sizeof(reply));
    }
}

void arp_tick(void) {
    for (int i = 0; i < ARP_CACHE_SIZE; i++) {
        if (g_cache[i].valid && !g_cache[i].is_static) {
            g_cache[i].age_ticks++;
            if (g_cache[i].age_ticks > 30000u) {
                g_cache[i].valid = 0;
            }
        }
    }
}
