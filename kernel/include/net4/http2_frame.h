#ifndef PROOS_NET4_HTTP2_FRAME_H
#define PROOS_NET4_HTTP2_FRAME_H
#include <stdint.h>
#include <stddef.h>
#define HTTP2_FRAME_MAX 64U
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
} http2_frame_item_t;
typedef struct {
    http2_frame_item_t items[HTTP2_FRAME_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} http2_frame_mgr_t;
/* HTTP/2 stream state tracker */
void http2_frame_init(http2_frame_mgr_t *m);
int  http2_frame_insert(http2_frame_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  http2_frame_lookup(http2_frame_mgr_t *m, uint64_t key, uint64_t *out_value);
int  http2_frame_update(http2_frame_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  http2_frame_remove(http2_frame_mgr_t *m, uint64_t key);
int  http2_frame_mark_dirty(http2_frame_mgr_t *m, uint64_t key);
size_t http2_frame_flush_dirty(http2_frame_mgr_t *m);
size_t http2_frame_gc_oldest(http2_frame_mgr_t *m, size_t max_evict);
size_t http2_frame_active_count(const http2_frame_mgr_t *m);
int  http2_frame_validate(const http2_frame_mgr_t *m);
#endif
