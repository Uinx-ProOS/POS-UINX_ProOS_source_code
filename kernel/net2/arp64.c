#include "net2/arp64.h"
#include <string.h>

void arp64_init(arp64_cache_t *c) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
}

void arp64_insert(arp64_cache_t *c, uint32_t ip, const uint8_t mac[6], uint32_t ttl) {
    if (!c || !mac) return;
    int slot = -1;
    for (int i = 0; i < ARP64_CACHE_SZ; i++) {
        if (c->entries[i].valid && c->entries[i].ip == ip) { slot = i; break; }
        if (!c->entries[i].valid && slot < 0) slot = i;
    }
    if (slot < 0) slot = 0;
    c->entries[slot].valid = 1;
    c->entries[slot].ip = ip;
    memcpy(c->entries[slot].mac, mac, 6);
    c->entries[slot].ttl = ttl;
}

int arp64_lookup(const arp64_cache_t *c, uint32_t ip, uint8_t out_mac[6]) {
    if (!c) return -1;
    for (int i = 0; i < ARP64_CACHE_SZ; i++) {
        if (c->entries[i].valid && c->entries[i].ip == ip) {
            if (out_mac) memcpy(out_mac, c->entries[i].mac, 6);
            return 0;
        }
    }
    return -1;
}

void arp64_tick(arp64_cache_t *c, uint32_t dt) {
    if (!c) return;
    for (int i = 0; i < ARP64_CACHE_SZ; i++) {
        if (!c->entries[i].valid) continue;
        if (c->entries[i].ttl <= dt) c->entries[i].valid = 0;
        else c->entries[i].ttl -= dt;
    }
}
