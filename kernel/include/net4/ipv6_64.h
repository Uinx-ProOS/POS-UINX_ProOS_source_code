#ifndef PROOS_NET4_IPV6_64_H
#define PROOS_NET4_IPV6_64_H
#include <stdint.h>
#include <stddef.h>
#define IPV6_64_MAX 64U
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
} ipv6_64_item_t;
typedef struct {
    ipv6_64_item_t items[IPV6_64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} ipv6_64_mgr_t;
/* IPv6 neighbor/prefix table */
void ipv6_64_init(ipv6_64_mgr_t *m);
int  ipv6_64_insert(ipv6_64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  ipv6_64_lookup(ipv6_64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  ipv6_64_update(ipv6_64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  ipv6_64_remove(ipv6_64_mgr_t *m, uint64_t key);
int  ipv6_64_mark_dirty(ipv6_64_mgr_t *m, uint64_t key);
size_t ipv6_64_flush_dirty(ipv6_64_mgr_t *m);
size_t ipv6_64_gc_oldest(ipv6_64_mgr_t *m, size_t max_evict);
size_t ipv6_64_active_count(const ipv6_64_mgr_t *m);
int  ipv6_64_validate(const ipv6_64_mgr_t *m);
#endif
