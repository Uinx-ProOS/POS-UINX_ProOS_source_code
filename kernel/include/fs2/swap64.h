#ifndef PROOS_FS2_SWAP64_H
#define PROOS_FS2_SWAP64_H

#include <stdint.h>

#define SWAP64_MAX_SLOTS 256

typedef struct {
    uint8_t  bitmap[SWAP64_MAX_SLOTS / 8];
    uint32_t total;
    uint32_t used;
    uint64_t swaps_out;
    uint64_t swaps_in;
} swap64_t;

int swap64_init(swap64_t *sw, uint32_t total_slots);
int swap64_alloc_slot(swap64_t *sw);
int swap64_free_slot(swap64_t *sw, int slot);

#endif
