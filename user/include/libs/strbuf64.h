#ifndef PROOS_LIBS_STRBUF64_H
#define PROOS_LIBS_STRBUF64_H
#include <stdint.h>
#include <stddef.h>
#define STRBUF64_MAX 64U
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
} strbuf64_item_t;
typedef struct {
    strbuf64_item_t items[STRBUF64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} strbuf64_mgr_t;
/* Safe string builder pool */
void strbuf64_init(strbuf64_mgr_t *m);
int  strbuf64_insert(strbuf64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  strbuf64_lookup(strbuf64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  strbuf64_update(strbuf64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  strbuf64_remove(strbuf64_mgr_t *m, uint64_t key);
int  strbuf64_mark_dirty(strbuf64_mgr_t *m, uint64_t key);
size_t strbuf64_flush_dirty(strbuf64_mgr_t *m);
size_t strbuf64_gc_oldest(strbuf64_mgr_t *m, size_t max_evict);
size_t strbuf64_active_count(const strbuf64_mgr_t *m);
int  strbuf64_validate(const strbuf64_mgr_t *m);
#endif
