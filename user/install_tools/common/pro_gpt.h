/*
 * ProOS Shared GPT/MBR Library
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#ifndef PROOS_PRO_GPT_H
#define PROOS_PRO_GPT_H

#include <stdint.h>
#include <stddef.h>

#define PRO_SECTOR_SIZE    512U
#define PRO_GPT_ENTRIES    128U
#define PRO_ENTRY_SIZE     128U
#define PRO_GPT_FIRST_LBA  34ULL
#define PRO_GPT_SIG        0x5452415020494645ULL /* "EFI PART" */

typedef struct {
    uint8_t  status;
    uint8_t  first_chs[3];
    uint8_t  type;
    uint8_t  last_chs[3];
    uint32_t first_lba;
    uint32_t sector_count;
} __attribute__((packed)) pro_mbr_part_t;

typedef struct {
    uint8_t        boot_code[446];
    pro_mbr_part_t part[4];
    uint16_t       signature;
} __attribute__((packed)) pro_mbr_t;

typedef struct {
    uint64_t signature;
    uint32_t revision;
    uint32_t header_size;
    uint32_t header_crc32;
    uint32_t reserved;
    uint64_t current_lba;
    uint64_t backup_lba;
    uint64_t first_usable_lba;
    uint64_t last_usable_lba;
    uint8_t  disk_guid[16];
    uint64_t part_entries_lba;
    uint32_t num_part_entries;
    uint32_t size_of_part_entry;
    uint32_t part_entries_crc32;
} __attribute__((packed)) pro_gpt_header_t;

typedef struct {
    uint8_t  type_guid[16];
    uint8_t  uniq_guid[16];
    uint64_t first_lba;
    uint64_t last_lba;
    uint64_t attributes;
    uint16_t name[36];
} __attribute__((packed)) pro_gpt_entry_t;

extern const uint8_t PRO_GUID_ESP[16];
extern const uint8_t PRO_GUID_ROOT[16];
extern const uint8_t PRO_GUID_SWAP[16];

uint32_t pro_crc32(const void *data, size_t len);
void     pro_set_utf16_name(pro_gpt_entry_t *entry, const char *src);
void     pro_get_utf16_name(const pro_gpt_entry_t *entry, char *dst, size_t dst_len);
void     pro_make_guid(uint8_t guid[16], uint32_t seed);
uint64_t pro_disk_sectors(const char *path);

int pro_gpt_init(const char *path, uint64_t total_sectors);
int pro_gpt_add_part(const char *path, const uint8_t type_guid[16],
                     uint64_t first_lba, uint64_t last_lba, const char *label);
int pro_gpt_verify(const char *path, pro_gpt_header_t *out_hdr);
int pro_gpt_list(const char *path);

#endif /* PROOS_PRO_GPT_H */
