#ifndef PROOS_NET4_TCP_SM64_H
#define PROOS_NET4_TCP_SM64_H
#include <stdint.h>
#include <stddef.h>
#define TCP_SM64_MAX 64U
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
} tcp_sm64_item_t;
typedef struct {
    tcp_sm64_item_t items[TCP_SM64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} tcp_sm64_mgr_t;
/* TCP state machine connection table */
void tcp_sm64_init(tcp_sm64_mgr_t *m);
int  tcp_sm64_insert(tcp_sm64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  tcp_sm64_lookup(tcp_sm64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  tcp_sm64_update(tcp_sm64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  tcp_sm64_remove(tcp_sm64_mgr_t *m, uint64_t key);
int  tcp_sm64_mark_dirty(tcp_sm64_mgr_t *m, uint64_t key);
size_t tcp_sm64_flush_dirty(tcp_sm64_mgr_t *m);
size_t tcp_sm64_gc_oldest(tcp_sm64_mgr_t *m, size_t max_evict);
size_t tcp_sm64_active_count(const tcp_sm64_mgr_t *m);
int  tcp_sm64_validate(const tcp_sm64_mgr_t *m);
#endif
