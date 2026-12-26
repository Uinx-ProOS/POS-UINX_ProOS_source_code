#ifndef PROOS_NET4_ARP_CACHE64_H
#define PROOS_NET4_ARP_CACHE64_H
#include <stdint.h>
#include <stddef.h>
#define ARP_CACHE64_MAX 64U
typedef struct {
    uint64_t id;
    uint64_t key;
    uint64_t value;
    uint64_t ts;
    uint32_t flags;
    uint32_t refcnt;
    uint8_t  valid;
    uint8_t  dirty;
    char     name[32];
} arp_cache64_item_t;
typedef struct {
    arp_cache64_item_t items[ARP_CACHE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} arp_cache64_mgr_t;
/* ARP neighbor TTL cache */
void arp_cache64_init(arp_cache64_mgr_t *m);
int  arp_cache64_insert(arp_cache64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  arp_cache64_lookup(arp_cache64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  arp_cache64_update(arp_cache64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  arp_cache64_remove(arp_cache64_mgr_t *m, uint64_t key);
int  arp_cache64_mark_dirty(arp_cache64_mgr_t *m, uint64_t key);
size_t arp_cache64_flush_dirty(arp_cache64_mgr_t *m);
size_t arp_cache64_gc_oldest(arp_cache64_mgr_t *m, size_t max_evict);
size_t arp_cache64_active_count(const arp_cache64_mgr_t *m);
int  arp_cache64_validate(const arp_cache64_mgr_t *m);
#endif
