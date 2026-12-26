#include "fs2/raid0_1.h"

int raid_map_block(const raid_cfg_t *cfg, uint64_t lba, int *out_disk, uint64_t *out_phys_lba) {
    if (!cfg || cfg->ndisks <= 0 || !out_disk || !out_phys_lba) return -1;
    if (cfg->level == 0) {
        if (cfg->stripe_blocks == 0) return -1;
        uint64_t stripe = lba / cfg->stripe_blocks;
        uint64_t off = lba % cfg->stripe_blocks;
        int disk = (int)(stripe % (uint64_t)cfg->ndisks);
        if (cfg->degraded_mask & (1u << disk)) return -2;
        *out_disk = disk;
        *out_phys_lba = (stripe / (uint64_t)cfg->ndisks) * cfg->stripe_blocks + off;
        return 0;
    } else if (cfg->level == 1) {
        for (int d = 0; d < cfg->ndisks; d++) {
            if (!(cfg->degraded_mask & (1u << d))) {
                *out_disk = d;
                *out_phys_lba = lba;
                return 0;
            }
        }
        return -2;
    }
    return -1;
}
