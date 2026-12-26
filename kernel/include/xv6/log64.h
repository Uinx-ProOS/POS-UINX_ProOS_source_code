#ifndef PROOS_XV6_LOG64_H
#define PROOS_XV6_LOG64_H

#include <stdint.h>
#include "xv6/bio64.h"

#define LOG64_MAX_BLOCKS 16

typedef struct {
    int      n;
    uint32_t block[LOG64_MAX_BLOCKS];
} log64_header_t;

typedef struct {
    spinlock64_t   lock;
    bio_cache_t   *bc;
    uint32_t       dev;
    uint32_t       start;
    uint32_t       size;
    int            outstanding;
    int            committing;
    log64_header_t lh;
    uint64_t       commits;
    uint64_t       replays;
} log64_t;

void log64_init(log64_t *lg, bio_cache_t *bc, uint32_t dev, uint32_t log_start, uint32_t log_size);
void log64_begin_op(log64_t *lg);
int  log64_write(log64_t *lg, bio_buf_t *b);
void log64_end_op(log64_t *lg);
int  log64_recover(log64_t *lg);

#endif
