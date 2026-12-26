#ifndef PROOS_IO_EVDEV64_H
#define PROOS_IO_EVDEV64_H
#include <stdint.h>
#include <stddef.h>
#define EVDEV64_MAX 128U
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
} evdev64_item_t;
typedef struct {
    evdev64_item_t items[EVDEV64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} evdev64_mgr_t;
/* Input event ring buffer */
void evdev64_init(evdev64_mgr_t *m);
int  evdev64_insert(evdev64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  evdev64_lookup(evdev64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  evdev64_update(evdev64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  evdev64_remove(evdev64_mgr_t *m, uint64_t key);
int  evdev64_mark_dirty(evdev64_mgr_t *m, uint64_t key);
size_t evdev64_flush_dirty(evdev64_mgr_t *m);
size_t evdev64_gc_oldest(evdev64_mgr_t *m, size_t max_evict);
size_t evdev64_active_count(const evdev64_mgr_t *m);
int  evdev64_validate(const evdev64_mgr_t *m);
#endif
