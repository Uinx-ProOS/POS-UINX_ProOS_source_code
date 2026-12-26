#ifndef PROOS_NET_ICMP_H
#define PROOS_NET_ICMP_H

#include <stdint.h>
#include "net/net_if.h"

#define ICMP_TYPE_ECHO_REPLY   0u
#define ICMP_TYPE_ECHO_REQUEST 8u

typedef struct __attribute__((packed)) {
    uint8_t  type;
    uint8_t  code;
    uint16_t checksum;
    uint16_t id;
    uint16_t seq;
} icmp_hdr_t;

void icmp_init(void);
int  icmp_send_echo(uint32_t dst_ip_ho, uint16_t id, uint16_t seq,
                    const void *data, uint16_t len);
void icmp_rx(net_if_t *iface, uint32_t src_ip_ho, uint32_t dst_ip_ho,
             const void *pkt, uint16_t len);
int  icmp_last_reply(uint16_t *out_id, uint16_t *out_seq, uint32_t *out_src_ip_ho);

#endif
