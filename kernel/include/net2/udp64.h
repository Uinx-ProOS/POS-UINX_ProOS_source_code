#ifndef PROOS_NET2_UDP64_H
#define PROOS_NET2_UDP64_H

#include <stdint.h>

int udp64_encode(uint8_t *buf, uint32_t cap, uint16_t src_port, uint16_t dst_port, const uint8_t *payload, uint16_t plen);
int udp64_decode(const uint8_t *buf, uint32_t len, uint16_t *src_port, uint16_t *dst_port, const uint8_t **payload, uint16_t *plen);

#endif
