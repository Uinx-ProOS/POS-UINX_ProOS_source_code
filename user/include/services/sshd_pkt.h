#ifndef PROOS_SVC_SSHD_PKT_H
#define PROOS_SVC_SSHD_PKT_H
#include <stdint.h>
#include <stddef.h>
#define SSHD_PKT_MAX 32U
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
} sshd_pkt_item_t;
typedef struct {
    sshd_pkt_item_t items[SSHD_PKT_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} sshd_pkt_mgr_t;
/* SSH packet session state */
void sshd_pkt_init(sshd_pkt_mgr_t *m);
int  sshd_pkt_insert(sshd_pkt_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  sshd_pkt_lookup(sshd_pkt_mgr_t *m, uint64_t key, uint64_t *out_value);
int  sshd_pkt_update(sshd_pkt_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  sshd_pkt_remove(sshd_pkt_mgr_t *m, uint64_t key);
int  sshd_pkt_mark_dirty(sshd_pkt_mgr_t *m, uint64_t key);
size_t sshd_pkt_flush_dirty(sshd_pkt_mgr_t *m);
size_t sshd_pkt_gc_oldest(sshd_pkt_mgr_t *m, size_t max_evict);
size_t sshd_pkt_active_count(const sshd_pkt_mgr_t *m);
int  sshd_pkt_validate(const sshd_pkt_mgr_t *m);
#endif
