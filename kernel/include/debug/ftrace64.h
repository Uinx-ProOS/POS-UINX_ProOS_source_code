#ifndef PROOS_DEBUG_FTRACE64_H
#define PROOS_DEBUG_FTRACE64_H
#include <stdint.h>
#include <stddef.h>
#define FTRACE64_MAX 128U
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
} ftrace64_item_t;
typedef struct {
    ftrace64_item_t items[FTRACE64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} ftrace64_mgr_t;
/* Function trace ring buffer */
void ftrace64_init(ftrace64_mgr_t *m);
int  ftrace64_insert(ftrace64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  ftrace64_lookup(ftrace64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  ftrace64_update(ftrace64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  ftrace64_remove(ftrace64_mgr_t *m, uint64_t key);
int  ftrace64_mark_dirty(ftrace64_mgr_t *m, uint64_t key);
size_t ftrace64_flush_dirty(ftrace64_mgr_t *m);
size_t ftrace64_gc_oldest(ftrace64_mgr_t *m, size_t max_evict);
size_t ftrace64_active_count(const ftrace64_mgr_t *m);
int  ftrace64_validate(const ftrace64_mgr_t *m);
#endif
