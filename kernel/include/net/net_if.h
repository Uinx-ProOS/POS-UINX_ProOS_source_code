#ifndef PROOS_NET_IF_H
#define PROOS_NET_IF_H

#include <stdint.h>
#include "net/net_buf.h"

#define NET_MAX_IFACES 4

typedef struct net_if {
    char     name[8];
    uint8_t  mac[6];
    uint32_t ip_addr;
    uint32_t netmask;
    uint32_t gateway;
    uint32_t dns_server;
    uint16_t mtu;
    uint8_t  up;
    uint8_t  is_loopback;
    uint64_t tx_packets;
    uint64_t rx_packets;
    uint64_t tx_errors;
    uint64_t rx_errors;
    int (*tx_frame)(struct net_if *iface, const void *frame, uint16_t len);
} net_if_t;

void      net_if_init(void);
net_if_t *net_if_register(const char *name, const uint8_t mac[6], uint16_t mtu,
                          uint8_t is_loopback,
                          int (*tx_frame)(net_if_t *, const void *, uint16_t));
net_if_t *net_if_find(const char *name);
net_if_t *net_if_default(void);
net_if_t *net_if_route(uint32_t dst_ip_ho);
void      net_if_set_config(net_if_t *iface, uint32_t ip_ho, uint32_t mask_ho,
                            uint32_t gw_ho, uint32_t dns_ho);
int       net_if_count(void);
net_if_t *net_if_get(int idx);

#endif
