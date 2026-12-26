#ifndef PROOS_NET4_NETLINK64_H
#define PROOS_NET4_NETLINK64_H
#include <stdint.h>
#include <stddef.h>
#define NETLINK64_MAX 64U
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
} netlink64_item_t;
typedef struct {
    netlink64_item_t items[NETLINK64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} netlink64_mgr_t;
/* Netlink kernel-userspace queue */
void netlink64_init(netlink64_mgr_t *m);
int  netlink64_insert(netlink64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  netlink64_lookup(netlink64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  netlink64_update(netlink64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  netlink64_remove(netlink64_mgr_t *m, uint64_t key);
int  netlink64_mark_dirty(netlink64_mgr_t *m, uint64_t key);
size_t netlink64_flush_dirty(netlink64_mgr_t *m);
size_t netlink64_gc_oldest(netlink64_mgr_t *m, size_t max_evict);
size_t netlink64_active_count(const netlink64_mgr_t *m);
int  netlink64_validate(const netlink64_mgr_t *m);
#endif
