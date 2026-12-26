#include "net/eth.h"
#include "net/arp.h"
#include "net/ipv4.h"

int eth_send(net_if_t *iface, const uint8_t dst_mac[6], uint16_t ethertype,
             const void *payload, uint16_t len) {
    if (!iface || !iface->up || !iface->tx_frame || !dst_mac || !payload) return -1;
    if ((uint32_t)ETH_HDR_LEN + len > NET_BUF_CAPACITY) return -2;

    uint8_t frame[NET_BUF_CAPACITY];
    eth_hdr_t *eh = (eth_hdr_t *)frame;
    net_memcpy(eh->dst, dst_mac, 6);
    net_memcpy(eh->src, iface->mac, 6);
    eh->ethertype = net_htons(ethertype);
    net_memcpy(frame + ETH_HDR_LEN, payload, len);

    uint16_t total = (uint16_t)(ETH_HDR_LEN + len);
    if (total < 60u && !iface->is_loopback) {
        net_memset(frame + total, 0, (uint32_t)(60u - total));
        total = 60u;
    }

    int rc = iface->tx_frame(iface, frame, total);
    if (rc == 0) iface->tx_packets++;
    else iface->tx_errors++;
    return rc;
}

void eth_rx(net_if_t *iface, const void *frame, uint16_t len) {
    if (!iface || !frame || len < ETH_HDR_LEN) {
        if (iface) iface->rx_errors++;
        return;
    }
    iface->rx_packets++;

    const uint8_t *bytes = (const uint8_t *)frame;
    const eth_hdr_t *eh = (const eth_hdr_t *)bytes;
    uint16_t etype = net_ntohs(eh->ethertype);
    const uint8_t *payload = bytes + ETH_HDR_LEN;
    uint16_t plen = (uint16_t)(len - ETH_HDR_LEN);

    if (etype == ETH_TYPE_ARP) {
        arp_rx(iface, payload, plen);
    } else if (etype == ETH_TYPE_IPV4) {
        ipv4_rx(iface, payload, plen);
    }
}
