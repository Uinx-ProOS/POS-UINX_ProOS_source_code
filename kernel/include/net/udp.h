#ifndef PROOS_NET_UDP_H
#define PROOS_NET_UDP_H

#include <stdint.h>

#define UDP_MAX_BINDS 16

typedef struct __attribute__((packed)) {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint16_t checksum;
} udp_hdr_t;

typedef void (*udp_rx_cb_t)(uint32_t src_ip_ho, uint16_t src_port,
                            uint16_t dst_port, const void *data, uint16_t len);

void     udp_init(void);
int      udp_bind(uint16_t port, udp_rx_cb_t cb);
void     udp_unbind(uint16_t port);
uint16_t udp_alloc_ephemeral(void);
int      udp_send(uint32_t dst_ip_ho, uint16_t src_port, uint16_t dst_port,
                  const void *data, uint16_t len);
void     udp_rx(uint32_t src_ip_ho, uint32_t dst_ip_ho,
                const void *pkt, uint16_t len);

#endif
