#ifndef PROOS_TC2_LIVE_VARS64_H
#define PROOS_TC2_LIVE_VARS64_H
#include <stdint.h>
typedef struct {
    uint64_t def;
    uint64_t use;
    uint64_t live_in;
    uint64_t live_out;
} live_block64_t;
void live_vars64_compute(live_block64_t *b, uint64_t succ_in);
#endif
