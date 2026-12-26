#ifndef PROOS_NET3_CIDRV6_H
#define PROOS_NET3_CIDRV6_H

#include <stdint.h>

typedef struct {
    uint8_t bytes[16];
} ipv6_addr_t;

int cidrv6_match(const ipv6_addr_t *ip, const ipv6_addr_t *net, uint8_t prefix_len);
int ipv6_is_loopback(const ipv6_addr_t *ip);

#endif
