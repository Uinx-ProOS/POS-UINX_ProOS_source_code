#ifndef PROOS_NET4_WIREGUARD_HDR_H
#define PROOS_NET4_WIREGUARD_HDR_H
#include <stdint.h>
#include <stddef.h>
#define WIREGUARD_HDR_MAX 32U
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
} wireguard_hdr_item_t;
typedef struct {
    wireguard_hdr_item_t items[WIREGUARD_HDR_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} wireguard_hdr_mgr_t;
/* WireGuard peer & handshake table */
void wireguard_hdr_init(wireguard_hdr_mgr_t *m);
int  wireguard_hdr_insert(wireguard_hdr_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  wireguard_hdr_lookup(wireguard_hdr_mgr_t *m, uint64_t key, uint64_t *out_value);
int  wireguard_hdr_update(wireguard_hdr_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  wireguard_hdr_remove(wireguard_hdr_mgr_t *m, uint64_t key);
int  wireguard_hdr_mark_dirty(wireguard_hdr_mgr_t *m, uint64_t key);
size_t wireguard_hdr_flush_dirty(wireguard_hdr_mgr_t *m);
size_t wireguard_hdr_gc_oldest(wireguard_hdr_mgr_t *m, size_t max_evict);
size_t wireguard_hdr_active_count(const wireguard_hdr_mgr_t *m);
int  wireguard_hdr_validate(const wireguard_hdr_mgr_t *m);
#endif
