#ifndef PROOS_FS2_RAID0_1_H
#define PROOS_FS2_RAID0_1_H

#include <stdint.h>

typedef struct {
    int      level; /* 0 or 1 */
    int      ndisks;
    uint32_t stripe_blocks;
    uint32_t degraded_mask;
} raid_cfg_t;

int raid_map_block(const raid_cfg_t *cfg, uint64_t lba, int *out_disk, uint64_t *out_phys_lba);

#endif
