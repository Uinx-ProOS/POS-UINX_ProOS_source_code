#ifndef PROOS_NET_ETH_H
#define PROOS_NET_ETH_H

#include <stdint.h>
#include "net/net_if.h"

#define ETH_HDR_LEN      14u
#define ETH_TYPE_IPV4    0x0800u
#define ETH_TYPE_ARP     0x0806u

typedef struct __attribute__((packed)) {
    uint8_t  dst[6];
    uint8_t  src[6];
    uint16_t ethertype;
} eth_hdr_t;

int eth_send(net_if_t *iface, const uint8_t dst_mac[6], uint16_t ethertype,
             const void *payload, uint16_t len);
void eth_rx(net_if_t *iface, const void *frame, uint16_t len);

#endif
