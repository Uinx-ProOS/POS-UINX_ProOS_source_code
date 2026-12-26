#ifndef PROOS_ADV_AUDIT64_H
#define PROOS_ADV_AUDIT64_H

#include <stdint.h>

#define AUDIT64_CAP 32

typedef struct {
    uint64_t ts_ms;
    uint32_t pid;
    uint32_t uid;
    uint32_t event_id;
    int32_t  result;
} audit64_rec_t;

typedef struct {
    audit64_rec_t recs[AUDIT64_CAP];
    uint32_t      head;
    uint32_t      count;
    uint32_t      enabled;
} audit64_t;

void audit64_init(audit64_t *a);
void audit64_log(audit64_t *a, uint64_t ts_ms, uint32_t pid, uint32_t uid, uint32_t event_id, int32_t result);
int  audit64_count_failures(const audit64_t *a);

#endif
