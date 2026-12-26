#ifndef PROOS_SVC_SERVICE_MGR_H
#define PROOS_SVC_SERVICE_MGR_H
#include <stdint.h>
#include <stddef.h>
#define SERVICE_MGR_MAX 64U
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
} service_mgr_item_t;
typedef struct {
    service_mgr_item_t items[SERVICE_MGR_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} service_mgr_mgr_t;
/* Service dependency & unit manager */
void service_mgr_init(service_mgr_mgr_t *m);
int  service_mgr_insert(service_mgr_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  service_mgr_lookup(service_mgr_mgr_t *m, uint64_t key, uint64_t *out_value);
int  service_mgr_update(service_mgr_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  service_mgr_remove(service_mgr_mgr_t *m, uint64_t key);
int  service_mgr_mark_dirty(service_mgr_mgr_t *m, uint64_t key);
size_t service_mgr_flush_dirty(service_mgr_mgr_t *m);
size_t service_mgr_gc_oldest(service_mgr_mgr_t *m, size_t max_evict);
size_t service_mgr_active_count(const service_mgr_mgr_t *m);
int  service_mgr_validate(const service_mgr_mgr_t *m);
#endif
