#ifndef PROOS_NET2_ETH64_H
#define PROOS_NET2_ETH64_H

#include <stdint.h>

#define ETH64_HDR_LEN 14u
#define ETH64_TYPE_IPV4 0x0800u
#define ETH64_TYPE_ARP  0x0806u

typedef struct {
    uint8_t  dst[6];
    uint8_t  src[6];
    uint16_t ethertype;
} eth64_hdr_t;

int eth64_encode(uint8_t *buf, uint32_t cap, const eth64_hdr_t *h, const uint8_t *payload, uint32_t plen);
int eth64_decode(const uint8_t *buf, uint32_t len, eth64_hdr_t *out, const uint8_t **payload, uint32_t *plen);
int eth64_mac_eq(const uint8_t a[6], const uint8_t b[6]);

#endif
