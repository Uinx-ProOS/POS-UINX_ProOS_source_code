#include "net/net_if.h"

static net_if_t g_ifaces[NET_MAX_IFACES];
static int g_iface_count = 0;

void net_if_init(void) {
    net_memset(g_ifaces, 0, (uint32_t)sizeof(g_ifaces));
    g_iface_count = 0;
}

net_if_t *net_if_register(const char *name, const uint8_t mac[6], uint16_t mtu,
                          uint8_t is_loopback,
                          int (*tx_frame)(net_if_t *, const void *, uint16_t)) {
    if (!name || g_iface_count >= NET_MAX_IFACES) return 0;
    net_if_t *nif = &g_ifaces[g_iface_count++];
    net_memset(nif, 0, (uint32_t)sizeof(*nif));
    int i = 0;
    while (name[i] && i < 7) { nif->name[i] = name[i]; i++; }
    nif->name[i] = '\0';
    if (mac) net_memcpy(nif->mac, mac, 6);
    nif->mtu = mtu ? mtu : 1500;
    nif->is_loopback = is_loopback;
    nif->tx_frame = tx_frame;
    nif->up = 1;
    return nif;
}

static int str_eq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a != *b) return 0;
        a++; b++;
    }
    return *a == *b;
}

net_if_t *net_if_find(const char *name) {
    if (!name) return 0;
    for (int i = 0; i < g_iface_count; i++) {
        if (str_eq(g_ifaces[i].name, name)) return &g_ifaces[i];
    }
    return 0;
}

net_if_t *net_if_default(void) {
    for (int i = 0; i < g_iface_count; i++) {
        if (g_ifaces[i].up && !g_ifaces[i].is_loopback) return &g_ifaces[i];
    }
    return g_iface_count > 0 ? &g_ifaces[0] : 0;
}

net_if_t *net_if_route(uint32_t dst_ip_ho) {
    if ((dst_ip_ho & 0xFF000000u) == 0x7F000000u) {
        net_if_t *lo = net_if_find("lo0");
        if (lo) return lo;
    }
    for (int i = 0; i < g_iface_count; i++) {
        net_if_t *nif = &g_ifaces[i];
        if (!nif->up) continue;
        if (nif->ip_addr == dst_ip_ho) return nif;
        if (nif->netmask && (dst_ip_ho & nif->netmask) == (nif->ip_addr & nif->netmask)) {
            return nif;
        }
    }
    return net_if_default();
}

void net_if_set_config(net_if_t *iface, uint32_t ip_ho, uint32_t mask_ho,
                       uint32_t gw_ho, uint32_t dns_ho) {
    if (!iface) return;
    iface->ip_addr    = ip_ho;
    iface->netmask    = mask_ho;
    iface->gateway    = gw_ho;
    iface->dns_server = dns_ho;
}

int net_if_count(void) { return g_iface_count; }
net_if_t *net_if_get(int idx) {
    if (idx < 0 || idx >= g_iface_count) return 0;
    return &g_ifaces[idx];
}
