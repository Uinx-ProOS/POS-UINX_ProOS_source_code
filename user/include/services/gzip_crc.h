#ifndef PROOS_SVC_GZIP_CRC_H
#define PROOS_SVC_GZIP_CRC_H
#include <stdint.h>
#include <stddef.h>
#define GZIP_CRC_MAX 32U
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
} gzip_crc_item_t;
typedef struct {
    gzip_crc_item_t items[GZIP_CRC_MAX];
    size_t count;
    uint64_t next_id;
    uint64_t hits;
    uint64_t misses;
    uint64_t evictions;
    uint64_t ops_total;
    uint64_t seq;
} gzip_crc_mgr_t;
/* Gzip stream header/CRC tracker */
void gzip_crc_init(gzip_crc_mgr_t *m);
int  gzip_crc_insert(gzip_crc_mgr_t *m, uint64_t key, uint64_t value, uint32_t flags, const char *name);
int  gzip_crc_lookup(gzip_crc_mgr_t *m, uint64_t key, uint64_t *out_value);
int  gzip_crc_update(gzip_crc_mgr_t *m, uint64_t key, uint64_t new_value, uint32_t flags);
int  gzip_crc_remove(gzip_crc_mgr_t *m, uint64_t key);
int  gzip_crc_mark_dirty(gzip_crc_mgr_t *m, uint64_t key);
size_t gzip_crc_flush_dirty(gzip_crc_mgr_t *m);
size_t gzip_crc_gc_oldest(gzip_crc_mgr_t *m, size_t max_evict);
size_t gzip_crc_active_count(const gzip_crc_mgr_t *m);
int  gzip_crc_validate(const gzip_crc_mgr_t *m);
#endif
