#include "net/net_buf.h"
#include "net/net_if.h"
#include "net/eth.h"
#include "net/arp.h"
#include "net/ipv4.h"
#include "net/icmp.h"
#include "net/udp.h"
#include "net/tcp.h"
#include "net/dns.h"
#include "net/socket.h"
#include "virtio_net64.h"

static int lo_tx(net_if_t *iface, const void *frame, uint16_t len) {
    eth_rx(iface, frame, len);
    return 0;
}

static int eth0_tx(net_if_t *iface, const void *frame, uint16_t len) {
    (void)iface;
    return virtio_net64_send(frame, len);
}

void net64_init(void) {
    net_buf_pool_init();
    net_if_init();
    arp_init();
    icmp_init();
    udp_init();
    tcp_init();
    dns_init();
    ksocket_init();

    uint8_t lo_mac[6] = {0, 0, 0, 0, 0, 1};
    net_if_t *lo = net_if_register("lo0", lo_mac, 1500, 1, lo_tx);
    net_if_set_config(lo, net_ip4(127,0,0,1), net_ip4(255,0,0,0), 0, 0);

    if (virtio_net64_init() == 0) {
        uint8_t mac[6];
        virtio_net64_get_mac(mac);
        net_if_t *eth0 = net_if_register("eth0", mac, 1500, 0, eth0_tx);
        net_if_set_config(eth0,
                          net_ip4(10,0,2,15),
                          net_ip4(255,255,255,0),
                          net_ip4(10,0,2,2),
                          net_ip4(10,0,2,3));
    }
}

void net64_poll(void) {
    net_if_t *eth0 = net_if_find("eth0");
    if (!eth0 || !virtio_net64_is_present()) return;
    uint8_t frame[NET_BUF_CAPACITY];
    for (int i = 0; i < 8; i++) {
        int n = virtio_net64_poll_rx(frame, (uint16_t)sizeof(frame));
        if (n <= 0) break;
        eth_rx(eth0, frame, (uint16_t)n);
    }
}

void net64_tick(void) {
    arp_tick();
    tcp_tick();
}

int net64_selftest(void) {
    const char msg[] = "proos-ping";
    if (icmp_send_echo(net_ip4(127,0,0,1), 0x1234, 1, msg, (uint16_t)sizeof(msg)) != 0) {
        return -1;
    }
    uint16_t rid = 0, rseq = 0;
    uint32_t rsrc = 0;
    if (!icmp_last_reply(&rid, &rseq, &rsrc)) return -2;
    if (rid != 0x1234 || rseq != 1 || rsrc != net_ip4(127,0,0,1)) return -3;
    return 0;
}
