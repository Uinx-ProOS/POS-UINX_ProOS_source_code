#ifndef PROOS_SYS_KLOG64_H
#define PROOS_SYS_KLOG64_H

#include <stdint.h>
#include <stddef.h>

#define KLOG64_LINES 32
#define KLOG64_MAX_MSG 96

enum {
    KLOG_EMERG = 0,
    KLOG_ERR   = 3,
    KLOG_WARN  = 4,
    KLOG_INFO  = 6,
    KLOG_DEBUG = 7
};

typedef struct {
    uint64_t ts_ms;
    uint8_t  level;
    char     msg[KLOG64_MAX_MSG];
} klog64_rec_t;

typedef struct {
    klog64_rec_t recs[KLOG64_LINES];
    uint32_t     head;
    uint32_t     count;
    uint8_t      min_level;
} klog64_t;

void klog64_init(klog64_t *l, uint8_t min_level);
void klog64_write(klog64_t *l, uint64_t ts_ms, uint8_t level, const char *msg);
int  klog64_read_idx(const klog64_t *l, uint32_t idx, klog64_rec_t *out);
uint32_t klog64_filter_count(const klog64_t *l, uint8_t max_level);

#endif
