#ifndef PROOS_NET_DNS_H
#define PROOS_NET_DNS_H

#include <stdint.h>

#define DNS_PORT       53u
#define DNS_CACHE_SIZE 16

typedef struct __attribute__((packed)) {
    uint16_t id;
    uint16_t flags;
    uint16_t qdcount;
    uint16_t ancount;
    uint16_t nscount;
    uint16_t arcount;
} dns_hdr_t;

void dns_init(void);
int  dns_encode_name(const char *host, uint8_t *out, uint16_t max_len);
int  dns_build_query(const char *host, uint16_t id, uint8_t *out, uint16_t max_len);
int  dns_parse_response(const uint8_t *pkt, uint16_t len, uint32_t *out_ip_ho, uint32_t *out_ttl);
int  dns_cache_lookup(const char *host, uint32_t *out_ip_ho);
void dns_cache_insert(const char *host, uint32_t ip_ho, uint32_t ttl);
int  dns_send_query(uint32_t server_ip_ho, const char *host, uint16_t id);

#endif
