#ifndef PROOS_NET2_ARP64_H
#define PROOS_NET2_ARP64_H

#include <stdint.h>

#define ARP64_CACHE_SZ 16

typedef struct {
    uint8_t  valid;
    uint32_t ip;
    uint8_t  mac[6];
    uint32_t ttl;
} arp64_entry_t;

typedef struct {
    arp64_entry_t entries[ARP64_CACHE_SZ];
} arp64_cache_t;

void arp64_init(arp64_cache_t *c);
void arp64_insert(arp64_cache_t *c, uint32_t ip, const uint8_t mac[6], uint32_t ttl);
int  arp64_lookup(const arp64_cache_t *c, uint32_t ip, uint8_t out_mac[6]);
void arp64_tick(arp64_cache_t *c, uint32_t dt);

#endif
