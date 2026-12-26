#ifndef PROOS_NET4_QUIC_VARINT_H
#define PROOS_NET4_QUIC_VARINT_H
#include <stdint.h>
#include <stddef.h>
#define QUIC_VARINT_MAX 64U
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
} quic_varint_item_t;
typedef struct {
    quic_varint_item_t items[QUIC_VARINT_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} quic_varint_mgr_t;
/* QUIC connection ID & varint tracker */
void quic_varint_init(quic_varint_mgr_t *m);
int  quic_varint_insert(quic_varint_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  quic_varint_lookup(quic_varint_mgr_t *m, uint64_t key, uint64_t *out_value);
int  quic_varint_update(quic_varint_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  quic_varint_remove(quic_varint_mgr_t *m, uint64_t key);
int  quic_varint_mark_dirty(quic_varint_mgr_t *m, uint64_t key);
size_t quic_varint_flush_dirty(quic_varint_mgr_t *m);
size_t quic_varint_gc_oldest(quic_varint_mgr_t *m, size_t max_evict);
size_t quic_varint_active_count(const quic_varint_mgr_t *m);
int  quic_varint_validate(const quic_varint_mgr_t *m);
#endif
