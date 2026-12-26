#ifndef PROOS_XV6_BIO64_H
#define PROOS_XV6_BIO64_H

#include <stdint.h>
#include "xv6/spinlock64.h"

#define BIO_BSIZE  512u
#define BIO_NBUF   32

#define B_VALID    0x01u
#define B_DIRTY    0x02u

typedef struct bio_buf {
    uint32_t        flags;
    uint32_t        dev;
    uint32_t        blockno;
    uint32_t        refcnt;
    uint8_t         data[BIO_BSIZE];
    struct bio_buf *prev;
    struct bio_buf *next;
} bio_buf_t;

typedef struct {
    int (*read_block)(void *ctx, uint32_t dev, uint32_t blockno, uint8_t data[BIO_BSIZE]);
    int (*write_block)(void *ctx, uint32_t dev, uint32_t blockno, const uint8_t data[BIO_BSIZE]);
    void *ctx;
} bio_disk_ops_t;

typedef struct {
    spinlock64_t   lock;
    bio_buf_t      buf[BIO_NBUF];
    bio_buf_t      head;
    bio_disk_ops_t disk;
    uint64_t       hits;
    uint64_t       misses;
    uint64_t       writes;
} bio_cache_t;

void       bio64_init(bio_cache_t *bc, const bio_disk_ops_t *ops);
bio_buf_t *bio64_get(bio_cache_t *bc, uint32_t dev, uint32_t blockno);
bio_buf_t *bio64_read(bio_cache_t *bc, uint32_t dev, uint32_t blockno);
int        bio64_write(bio_cache_t *bc, bio_buf_t *b);
void       bio64_relse(bio_cache_t *bc, bio_buf_t *b);
void       bio64_sync_all(bio_cache_t *bc);

#endif
