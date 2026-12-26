#ifndef PROOS_DRV_MBR_GPT64_H
#define PROOS_DRV_MBR_GPT64_H

#include <stdint.h>

typedef struct {
    uint8_t  status;
    uint8_t  type;
    uint32_t lba_start;
    uint32_t sectors;
} mbr_part_t;

int mbr64_build(uint8_t sector[512], const mbr_part_t parts[4]);
int mbr64_parse(const uint8_t sector[512], mbr_part_t parts[4], int *out_valid_parts);
int gpt64_check_header(const uint8_t sector[512], uint64_t *out_my_lba, uint32_t *out_num_parts);

#endif
