#include "drivers/mbr_gpt64.h"
#include <string.h>

static void put_u32_le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu); p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu); p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static uint32_t get_u32_le(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint64_t get_u64_le(const uint8_t *p) {
    return (uint64_t)get_u32_le(p) | ((uint64_t)get_u32_le(p + 4) << 32);
}

int mbr64_build(uint8_t sector[512], const mbr_part_t parts[4]) {
    if (!sector || !parts) return -1;
    memset(sector, 0, 512);
    for (int i = 0; i < 4; i++) {
        uint8_t *e = sector + 446 + i * 16;
        e[0] = parts[i].status;
        e[4] = parts[i].type;
        put_u32_le(e + 8, parts[i].lba_start);
        put_u32_le(e + 12, parts[i].sectors);
    }
    sector[510] = 0x55u;
    sector[511] = 0xAAu;
    return 0;
}

int mbr64_parse(const uint8_t sector[512], mbr_part_t parts[4], int *out_valid_parts) {
    if (!sector || !parts) return -1;
    if (sector[510] != 0x55u || sector[511] != 0xAAu) return -1;
    int valid = 0;
    for (int i = 0; i < 4; i++) {
        const uint8_t *e = sector + 446 + i * 16;
        parts[i].status = e[0];
        parts[i].type = e[4];
        parts[i].lba_start = get_u32_le(e + 8);
        parts[i].sectors = get_u32_le(e + 12);
        if (parts[i].type != 0 && parts[i].sectors > 0) valid++;
    }
    if (out_valid_parts) *out_valid_parts = valid;
    return 0;
}

int gpt64_check_header(const uint8_t sector[512], uint64_t *out_my_lba, uint32_t *out_num_parts) {
    if (!sector || memcmp(sector, "EFI PART", 8) != 0) return -1;
    if (out_my_lba) *out_my_lba = get_u64_le(sector + 24);
    if (out_num_parts) *out_num_parts = get_u32_le(sector + 80);
    return 0;
}
