#ifndef PROOS_SVC_INI_WRITER_H
#define PROOS_SVC_INI_WRITER_H
#include <stdint.h>
#include <stddef.h>
#define INI_WRITER_MAX 64U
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
} ini_writer_item_t;
typedef struct {
    ini_writer_item_t items[INI_WRITER_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} ini_writer_mgr_t;
/* INI config key-value writer */
void ini_writer_init(ini_writer_mgr_t *m);
int  ini_writer_insert(ini_writer_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  ini_writer_lookup(ini_writer_mgr_t *m, uint64_t key, uint64_t *out_value);
int  ini_writer_update(ini_writer_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  ini_writer_remove(ini_writer_mgr_t *m, uint64_t key);
int  ini_writer_mark_dirty(ini_writer_mgr_t *m, uint64_t key);
size_t ini_writer_flush_dirty(ini_writer_mgr_t *m);
size_t ini_writer_gc_oldest(ini_writer_mgr_t *m, size_t max_evict);
size_t ini_writer_active_count(const ini_writer_mgr_t *m);
int  ini_writer_validate(const ini_writer_mgr_t *m);
#endif
