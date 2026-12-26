#ifndef PROOS_SEC_SECCOMP64_H
#define PROOS_SEC_SECCOMP64_H
#include <stdint.h>
#include <stddef.h>
#define SECCOMP64_MAX 64U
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
} seccomp64_item_t;
typedef struct {
    seccomp64_item_t items[SECCOMP64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} seccomp64_mgr_t;
/* Syscall filter policy table */
void seccomp64_init(seccomp64_mgr_t *m);
int  seccomp64_insert(seccomp64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  seccomp64_lookup(seccomp64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  seccomp64_update(seccomp64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  seccomp64_remove(seccomp64_mgr_t *m, uint64_t key);
int  seccomp64_mark_dirty(seccomp64_mgr_t *m, uint64_t key);
size_t seccomp64_flush_dirty(seccomp64_mgr_t *m);
size_t seccomp64_gc_oldest(seccomp64_mgr_t *m, size_t max_evict);
size_t seccomp64_active_count(const seccomp64_mgr_t *m);
int  seccomp64_validate(const seccomp64_mgr_t *m);
#endif
