#ifndef PROOS_SVC_DHCPC64_H
#define PROOS_SVC_DHCPC64_H
#include <stdint.h>
#include <stddef.h>
#define DHCPC64_MAX 16U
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
} dhcpc64_item_t;
typedef struct {
    dhcpc64_item_t items[DHCPC64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} dhcpc64_mgr_t;
/* DHCP client lease tracker */
void dhcpc64_init(dhcpc64_mgr_t *m);
int  dhcpc64_insert(dhcpc64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  dhcpc64_lookup(dhcpc64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  dhcpc64_update(dhcpc64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  dhcpc64_remove(dhcpc64_mgr_t *m, uint64_t key);
int  dhcpc64_mark_dirty(dhcpc64_mgr_t *m, uint64_t key);
size_t dhcpc64_flush_dirty(dhcpc64_mgr_t *m);
size_t dhcpc64_gc_oldest(dhcpc64_mgr_t *m, size_t max_evict);
size_t dhcpc64_active_count(const dhcpc64_mgr_t *m);
int  dhcpc64_validate(const dhcpc64_mgr_t *m);
#endif
