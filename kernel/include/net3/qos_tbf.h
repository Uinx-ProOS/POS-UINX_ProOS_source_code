#ifndef PROOS_NET3_QOS_TBF_H
#define PROOS_NET3_QOS_TBF_H

#include <stdint.h>

typedef struct {
    uint64_t tokens;
    uint64_t capacity;
    uint64_t rate_per_sec;
    uint64_t last_ms;
    uint64_t dropped;
} qos_tbf_t;

void qos_tbf_init(qos_tbf_t *t, uint64_t rate_per_sec, uint64_t burst_bytes, uint64_t now_ms);
int  qos_tbf_consume(qos_tbf_t *t, uint64_t bytes, uint64_t now_ms);

#endif
