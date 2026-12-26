#ifndef PROOS_DEBUG_TRACE_EVENT64_H
#define PROOS_DEBUG_TRACE_EVENT64_H
#include <stdint.h>
#include <stddef.h>
#define TRACE_EVENT64_MAX 128U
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
} trace_event64_item_t;
typedef struct {
    trace_event64_item_t items[TRACE_EVENT64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} trace_event64_mgr_t;
/* Typed trace event logger */
void trace_event64_init(trace_event64_mgr_t *m);
int  trace_event64_insert(trace_event64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  trace_event64_lookup(trace_event64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  trace_event64_update(trace_event64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  trace_event64_remove(trace_event64_mgr_t *m, uint64_t key);
int  trace_event64_mark_dirty(trace_event64_mgr_t *m, uint64_t key);
size_t trace_event64_flush_dirty(trace_event64_mgr_t *m);
size_t trace_event64_gc_oldest(trace_event64_mgr_t *m, size_t max_evict);
size_t trace_event64_active_count(const trace_event64_mgr_t *m);
int  trace_event64_validate(const trace_event64_mgr_t *m);
#endif
