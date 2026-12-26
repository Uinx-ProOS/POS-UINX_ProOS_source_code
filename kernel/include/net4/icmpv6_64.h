#ifndef PROOS_NET4_ICMPV6_64_H
#define PROOS_NET4_ICMPV6_64_H
#include <stdint.h>
#include <stddef.h>
#define ICMPV6_64_MAX 64U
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
} icmpv6_64_item_t;
typedef struct {
    icmpv6_64_item_t items[ICMPV6_64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} icmpv6_64_mgr_t;
/* ICMPv6 event & NDP cache */
void icmpv6_64_init(icmpv6_64_mgr_t *m);
int  icmpv6_64_insert(icmpv6_64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  icmpv6_64_lookup(icmpv6_64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  icmpv6_64_update(icmpv6_64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  icmpv6_64_remove(icmpv6_64_mgr_t *m, uint64_t key);
int  icmpv6_64_mark_dirty(icmpv6_64_mgr_t *m, uint64_t key);
size_t icmpv6_64_flush_dirty(icmpv6_64_mgr_t *m);
size_t icmpv6_64_gc_oldest(icmpv6_64_mgr_t *m, size_t max_evict);
size_t icmpv6_64_active_count(const icmpv6_64_mgr_t *m);
int  icmpv6_64_validate(const icmpv6_64_mgr_t *m);
#endif
