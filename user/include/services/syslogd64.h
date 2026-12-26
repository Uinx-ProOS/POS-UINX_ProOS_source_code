#ifndef PROOS_SVC_SYSLOGD64_H
#define PROOS_SVC_SYSLOGD64_H
#include <stdint.h>
#include <stddef.h>
#define SYSLOGD64_MAX 64U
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
} syslogd64_item_t;
typedef struct {
    syslogd64_item_t items[SYSLOGD64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} syslogd64_mgr_t;
/* Syslog message buffer & filter */
void syslogd64_init(syslogd64_mgr_t *m);
int  syslogd64_insert(syslogd64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  syslogd64_lookup(syslogd64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  syslogd64_update(syslogd64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  syslogd64_remove(syslogd64_mgr_t *m, uint64_t key);
int  syslogd64_mark_dirty(syslogd64_mgr_t *m, uint64_t key);
size_t syslogd64_flush_dirty(syslogd64_mgr_t *m);
size_t syslogd64_gc_oldest(syslogd64_mgr_t *m, size_t max_evict);
size_t syslogd64_active_count(const syslogd64_mgr_t *m);
int  syslogd64_validate(const syslogd64_mgr_t *m);
#endif
