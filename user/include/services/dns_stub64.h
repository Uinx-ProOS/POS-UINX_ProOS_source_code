#ifndef PROOS_SVC_DNS_STUB64_H
#define PROOS_SVC_DNS_STUB64_H
#include <stdint.h>
#include <stddef.h>
#define DNS_STUB64_MAX 64U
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
} dns_stub64_item_t;
typedef struct {
    dns_stub64_item_t items[DNS_STUB64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} dns_stub64_mgr_t;
/* DNS stub resolver TTL cache */
void dns_stub64_init(dns_stub64_mgr_t *m);
int  dns_stub64_insert(dns_stub64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  dns_stub64_lookup(dns_stub64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  dns_stub64_update(dns_stub64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  dns_stub64_remove(dns_stub64_mgr_t *m, uint64_t key);
int  dns_stub64_mark_dirty(dns_stub64_mgr_t *m, uint64_t key);
size_t dns_stub64_flush_dirty(dns_stub64_mgr_t *m);
size_t dns_stub64_gc_oldest(dns_stub64_mgr_t *m, size_t max_evict);
size_t dns_stub64_active_count(const dns_stub64_mgr_t *m);
int  dns_stub64_validate(const dns_stub64_mgr_t *m);
#endif
