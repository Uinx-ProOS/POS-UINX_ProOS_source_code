#ifndef PROOS_NET2_IPV4_64_H
#define PROOS_NET2_IPV4_64_H

#include <stdint.h>

uint16_t ipv4_64_checksum(const uint8_t *data, uint32_t len);
uint32_t ipv4_64_make(uint8_t a, uint8_t b, uint8_t c, uint8_t d);
int      ipv4_64_cidr_match(uint32_t ip, uint32_t net, uint8_t prefix_len);
int      ipv4_64_encode_hdr(uint8_t out[20], uint32_t src, uint32_t dst, uint8_t proto, uint16_t payload_len, uint8_t ttl);

#endif
