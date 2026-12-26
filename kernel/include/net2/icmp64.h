#ifndef PROOS_NET2_ICMP64_H
#define PROOS_NET2_ICMP64_H

#include <stdint.h>

#define ICMP64_ECHO_REPLY 0u
#define ICMP64_ECHO_REQ   8u

int icmp64_build_echo(uint8_t *buf, uint32_t cap, uint8_t type, uint16_t id, uint16_t seq, const uint8_t *data, uint32_t len);
int icmp64_verify(const uint8_t *buf, uint32_t len, uint8_t *out_type, uint16_t *out_seq);

#endif
