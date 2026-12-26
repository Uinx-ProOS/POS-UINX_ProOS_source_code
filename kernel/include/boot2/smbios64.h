#ifndef PROOS_BOOT2_SMBIOS64_H
#define PROOS_BOOT2_SMBIOS64_H
#include <stdint.h>
#include <stddef.h>
#define SMBIOS64_MAX 32U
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
} smbios64_item_t;
typedef struct {
    smbios64_item_t items[SMBIOS64_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} smbios64_mgr_t;
/* SMBIOS record index */
void smbios64_init(smbios64_mgr_t *m);
int  smbios64_insert(smbios64_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  smbios64_lookup(smbios64_mgr_t *m, uint64_t key, uint64_t *out_value);
int  smbios64_update(smbios64_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  smbios64_remove(smbios64_mgr_t *m, uint64_t key);
int  smbios64_mark_dirty(smbios64_mgr_t *m, uint64_t key);
size_t smbios64_flush_dirty(smbios64_mgr_t *m);
size_t smbios64_gc_oldest(smbios64_mgr_t *m, size_t max_evict);
size_t smbios64_active_count(const smbios64_mgr_t *m);
int  smbios64_validate(const smbios64_mgr_t *m);
#endif
