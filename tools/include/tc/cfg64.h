#ifndef PROOS_TC_CFG64_H
#define PROOS_TC_CFG64_H

#include <stdint.h>

#define CFG64_MAX_BLOCKS 32

typedef struct {
    uint32_t succ_mask;
    uint32_t pred_mask;
} cfg64_bb_t;

typedef struct {
    cfg64_bb_t blocks[CFG64_MAX_BLOCKS];
    int        nblocks;
} cfg64_t;

void     cfg64_init(cfg64_t *g);
int      cfg64_new_block(cfg64_t *g);
int      cfg64_add_edge(cfg64_t *g, int from, int to);
uint32_t cfg64_reachable(const cfg64_t *g, int entry);

#endif
