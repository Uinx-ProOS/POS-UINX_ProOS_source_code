#ifndef PROOS_IO_CHARDEV64_H
#define PROOS_IO_CHARDEV64_H
#include <stdint.h>
#include <stddef.h>
#define CHARDEV64_MAX 64U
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
} chardev64_item_t;
typedef struct {
    chardev64_item_t items[CHARDEV64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} chardev64_mgr_t;
/* Character device major/minor registry */
void chardev64_init(chardev64_mgr_t *m);
int  chardev64_insert(chardev64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  chardev64_lookup(chardev64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  chardev64_update(chardev64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  chardev64_remove(chardev64_mgr_t *m, uint64_t key);
int  chardev64_mark_dirty(chardev64_mgr_t *m, uint64_t key);
size_t chardev64_flush_dirty(chardev64_mgr_t *m);
size_t chardev64_gc_oldest(chardev64_mgr_t *m, size_t max_evict);
size_t chardev64_active_count(const chardev64_mgr_t *m);
int  chardev64_validate(const chardev64_mgr_t *m);
#endif
