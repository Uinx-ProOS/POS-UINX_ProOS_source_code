#ifndef PROOS_NET_ARP_H
#define PROOS_NET_ARP_H

#include <stdint.h>
#include "net/net_if.h"

#define ARP_CACHE_SIZE 32
#define ARP_OP_REQUEST 1u
#define ARP_OP_REPLY   2u

typedef struct __attribute__((packed)) {
    uint16_t htype;
    uint16_t ptype;
    uint8_t  hlen;
    uint8_t  plen;
    uint16_t op;
    uint8_t  sha[6];
    uint32_t spa;
    uint8_t  tha[6];
    uint32_t tpa;
} arp_pkt_t;

typedef struct {
    uint32_t ip_ho;
    uint8_t  mac[6];
    uint32_t age_ticks;
    uint8_t  valid;
    uint8_t  is_static;
} arp_entry_t;

void arp_init(void);
void arp_insert(uint32_t ip_ho, const uint8_t mac[6], uint8_t is_static);
int  arp_lookup(uint32_t ip_ho, uint8_t out_mac[6]);
int  arp_send_request(net_if_t *iface, uint32_t target_ip_ho);
void arp_rx(net_if_t *iface, const void *pkt, uint16_t len);
void arp_tick(void);

#endif
