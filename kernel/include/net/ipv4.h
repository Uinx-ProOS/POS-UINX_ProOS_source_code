#ifndef PROOS_NET_IPV4_H
#define PROOS_NET_IPV4_H

#include <stdint.h>
#include "net/net_if.h"

#define IP_HDR_LEN   20u
#define IP_PROTO_ICMP 1u
#define IP_PROTO_TCP  6u
#define IP_PROTO_UDP  17u

typedef struct __attribute__((packed)) {
    uint8_t  ver_ihl;
    uint8_t  tos;
    uint16_t total_len;
    uint16_t id;
    uint16_t flags_frag;
    uint8_t  ttl;
    uint8_t  proto;
    uint16_t checksum;
    uint32_t src_ip;
    uint32_t dst_ip;
} ipv4_hdr_t;

int  ipv4_send(uint32_t dst_ip_ho, uint8_t proto, const void *payload, uint16_t len);
void ipv4_rx(net_if_t *iface, const void *pkt, uint16_t len);

#endif
