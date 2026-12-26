#ifndef PROOS_NET2_DHCP64_H
#define PROOS_NET2_DHCP64_H

#include <stdint.h>

#define DHCP_OPT_SUBNET 1u
#define DHCP_OPT_ROUTER 3u
#define DHCP_OPT_LEASE  51u
#define DHCP_OPT_TYPE   53u
#define DHCP_OPT_END    255u

typedef struct {
    uint8_t  msg_type;
    uint32_t subnet_mask;
    uint32_t router_ip;
    uint32_t lease_secs;
} dhcp64_opts_t;

int dhcp64_encode_discover_opts(uint8_t *buf, uint32_t cap);
int dhcp64_parse_opts(const uint8_t *buf, uint32_t len, dhcp64_opts_t *out);

#endif
