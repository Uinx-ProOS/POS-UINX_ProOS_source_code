/*
 * ProOS Shared GPT/MBR Library Implementation
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#include "pro_gpt.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

const uint8_t PRO_GUID_ESP[16] = {
    0x28, 0x73, 0x2A, 0xC1, 0x1F, 0xF8, 0xD2, 0x11,
    0xBA, 0x4B, 0x00, 0xA0, 0xC9, 0x3E, 0xC9, 0x3B
};
const uint8_t PRO_GUID_ROOT[16] = {
    0xAF, 0x3D, 0xC6, 0x0F, 0x83, 0x84, 0x72, 0x47,
    0x8E, 0x79, 0x3D, 0x69, 0xD8, 0x47, 0x7D, 0xE4
};
const uint8_t PRO_GUID_SWAP[16] = {
    0x6D, 0xFD, 0x57, 0x06, 0xAB, 0xA4, 0xC4, 0x43,
    0x84, 0xE5, 0x09, 0x33, 0xC8, 0x4B, 0x4F, 0x4F
};

uint32_t pro_crc32(const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    uint32_t crc = 0xFFFFFFFFU;
    for (size_t i = 0; i < len; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++) {
            uint32_t mask = -(crc & 1U);
            crc = (crc >> 1) ^ (0xEDB88320U & mask);
        }
    }
    return ~crc;
}

void pro_set_utf16_name(pro_gpt_entry_t *entry, const char *src) {
    uint16_t tmp[36];
    memset(tmp, 0, sizeof(tmp));
    for (size_t i = 0; i < 35 && src && src[i] != '\0'; i++) {
        tmp[i] = (uint8_t)src[i];
    }
    memcpy(entry->name, tmp, sizeof(tmp));
}

void pro_get_utf16_name(const pro_gpt_entry_t *entry, char *dst, size_t dst_len) {
    uint16_t tmp[36];
    memcpy(tmp, entry->name, sizeof(tmp));
    size_t i = 0;
    for (; i < 35 && i + 1 < dst_len && tmp[i] != 0; i++) {
        dst[i] = (tmp[i] < 128U) ? (char)tmp[i] : '?';
    }
    dst[i] = '\0';
}

void pro_make_guid(uint8_t guid[16], uint32_t seed) {
    for (int i = 0; i < 16; i++) {
        seed = seed * 1664525U + 1013904223U;
        guid[i] = (uint8_t)((seed >> 24) ^ (uint32_t)(i * 29U));
    }
    guid[6] = (uint8_t)((guid[6] & 0x0FU) | 0x40U);
    guid[8] = (uint8_t)((guid[8] & 0x3FU) | 0x80U);
}

static int write_at(FILE *fp, uint64_t lba, const void *buf, size_t len) {
    if (fseek(fp, (long)(lba * PRO_SECTOR_SIZE), SEEK_SET) != 0) return -1;
    return fwrite(buf, 1, len, fp) == len ? 0 : -1;
}

static int read_at(FILE *fp, uint64_t lba, void *buf, size_t len) {
    if (fseek(fp, (long)(lba * PRO_SECTOR_SIZE), SEEK_SET) != 0) return -1;
    return fread(buf, 1, len, fp) == len ? 0 : -1;
}

uint64_t pro_disk_sectors(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return 0;
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return 0;
    }
    long sz = ftell(fp);
    fclose(fp);
    return (sz > 0) ? (uint64_t)(sz / (long)PRO_SECTOR_SIZE) : 0;
}

static int write_headers_and_entries(FILE *fp, uint64_t total_sectors,
                                     const pro_gpt_entry_t entries[PRO_GPT_ENTRIES],
                                     const uint8_t disk_guid[16]) {
    uint64_t last_lba = total_sectors - 1ULL;
    uint64_t backup_entries_lba = last_lba - 32ULL;
    uint64_t last_usable_lba = backup_entries_lba - 1ULL;
    uint32_t entries_crc = pro_crc32(entries, PRO_GPT_ENTRIES * PRO_ENTRY_SIZE);

    pro_mbr_t mbr;
    memset(&mbr, 0, sizeof(mbr));
    mbr.part[0].type = 0xEE;
    mbr.part[0].first_lba = 1U;
    mbr.part[0].sector_count = (total_sectors - 1ULL > 0xFFFFFFFFULL)
                                   ? 0xFFFFFFFFU : (uint32_t)(total_sectors - 1ULL);
    mbr.signature = 0xAA55U;

    pro_gpt_header_t hdr;
    memset(&hdr, 0, sizeof(hdr));
    hdr.signature = PRO_GPT_SIG;
    hdr.revision = 0x00010000U;
    hdr.header_size = 92U;
    hdr.current_lba = 1ULL;
    hdr.backup_lba = last_lba;
    hdr.first_usable_lba = PRO_GPT_FIRST_LBA;
    hdr.last_usable_lba = last_usable_lba;
    memcpy(hdr.disk_guid, disk_guid, 16);
    hdr.part_entries_lba = 2ULL;
    hdr.num_part_entries = PRO_GPT_ENTRIES;
    hdr.size_of_part_entry = PRO_ENTRY_SIZE;
    hdr.part_entries_crc32 = entries_crc;
    hdr.header_crc32 = pro_crc32(&hdr, 92U);

    pro_gpt_header_t bhdr = hdr;
    bhdr.header_crc32 = 0U;
    bhdr.current_lba = last_lba;
    bhdr.backup_lba = 1ULL;
    bhdr.part_entries_lba = backup_entries_lba;
    bhdr.header_crc32 = pro_crc32(&bhdr, 92U);

    uint8_t sec[PRO_SECTOR_SIZE];
    int rc = 0;
    rc |= write_at(fp, 0ULL, &mbr, sizeof(mbr));
    memset(sec, 0, sizeof(sec));
    memcpy(sec, &hdr, sizeof(hdr));
    rc |= write_at(fp, 1ULL, sec, sizeof(sec));
    rc |= write_at(fp, 2ULL, entries, PRO_GPT_ENTRIES * PRO_ENTRY_SIZE);
    rc |= write_at(fp, backup_entries_lba, entries, PRO_GPT_ENTRIES * PRO_ENTRY_SIZE);
    memset(sec, 0, sizeof(sec));
    memcpy(sec, &bhdr, sizeof(bhdr));
    rc |= write_at(fp, last_lba, sec, sizeof(sec));
    fflush(fp);
    return rc == 0 ? 0 : -1;
}

int pro_gpt_init(const char *path, uint64_t total_sectors) {
    if (total_sectors < 2048ULL) return -1;
    FILE *fp = fopen(path, "r+b");
    if (!fp) fp = fopen(path, "w+b");
    if (!fp) return -1;

    uint8_t zero[PRO_SECTOR_SIZE];
    memset(zero, 0, sizeof(zero));
    if (write_at(fp, total_sectors - 1ULL, zero, sizeof(zero)) != 0) {
        fclose(fp);
        return -1;
    }

    pro_gpt_entry_t entries[PRO_GPT_ENTRIES];
    memset(entries, 0, sizeof(entries));
    uint8_t disk_guid[16];
    pro_make_guid(disk_guid, 0x50524F53U);
    int rc = write_headers_and_entries(fp, total_sectors, entries, disk_guid);
    fclose(fp);
    return rc;
}

int pro_gpt_verify(const char *path, pro_gpt_header_t *out_hdr) {
    FILE *fp = fopen(path, "rb");
    if (!fp) return -1;

    pro_mbr_t mbr;
    if (read_at(fp, 0ULL, &mbr, sizeof(mbr)) != 0 ||
        mbr.signature != 0xAA55U || mbr.part[0].type != 0xEE) {
        fclose(fp);
        return -1;
    }

    uint8_t sec[PRO_SECTOR_SIZE];
    if (read_at(fp, 1ULL, sec, sizeof(sec)) != 0) {
        fclose(fp);
        return -1;
    }
    pro_gpt_header_t hdr;
    memcpy(&hdr, sec, sizeof(hdr));
    if (hdr.signature != PRO_GPT_SIG || hdr.header_size != 92U) {
        fclose(fp);
        return -1;
    }

    uint32_t saved = hdr.header_crc32;
    hdr.header_crc32 = 0U;
    if (pro_crc32(&hdr, 92U) != saved) {
        fclose(fp);
        return -1;
    }
    hdr.header_crc32 = saved;

    pro_gpt_entry_t entries[PRO_GPT_ENTRIES];
    if (read_at(fp, hdr.part_entries_lba, entries, sizeof(entries)) != 0 ||
        pro_crc32(entries, sizeof(entries)) != hdr.part_entries_crc32) {
        fclose(fp);
        return -1;
    }

    if (read_at(fp, hdr.backup_lba, sec, sizeof(sec)) != 0) {
        fclose(fp);
        return -1;
    }
    pro_gpt_header_t bhdr;
    memcpy(&bhdr, sec, sizeof(bhdr));
    uint32_t bsaved = bhdr.header_crc32;
    bhdr.header_crc32 = 0U;
    if (bhdr.signature != PRO_GPT_SIG || pro_crc32(&bhdr, 92U) != bsaved) {
        fclose(fp);
        return -1;
    }

    if (out_hdr) *out_hdr = hdr;
    fclose(fp);
    return 0;
}

int pro_gpt_add_part(const char *path, const uint8_t type_guid[16],
                     uint64_t first_lba, uint64_t last_lba, const char *label) {
    pro_gpt_header_t hdr;
    if (pro_gpt_verify(path, &hdr) != 0) return -1;

    FILE *fp = fopen(path, "r+b");
    if (!fp) return -1;

    pro_gpt_entry_t entries[PRO_GPT_ENTRIES];
    if (read_at(fp, hdr.part_entries_lba, entries, sizeof(entries)) != 0) {
        fclose(fp);
        return -1;
    }

    if (last_lba == 0ULL || last_lba > hdr.last_usable_lba) {
        last_lba = hdr.last_usable_lba;
    }
    if (first_lba < hdr.first_usable_lba || first_lba > last_lba) {
        fclose(fp);
        return -1;
    }

    int slot = -1;
    for (int i = 0; i < (int)PRO_GPT_ENTRIES; i++) {
        if (entries[i].first_lba == 0ULL && entries[i].last_lba == 0ULL) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        fclose(fp);
        return -1;
    }

    memcpy(entries[slot].type_guid, type_guid, 16);
    pro_make_guid(entries[slot].uniq_guid, (uint32_t)(0x50524F10U + (uint32_t)slot));
    entries[slot].first_lba = first_lba;
    entries[slot].last_lba = last_lba;
    pro_set_utf16_name(&entries[slot], label ? label : "ProOS-Part");

    int rc = write_headers_and_entries(fp, hdr.backup_lba + 1ULL, entries, hdr.disk_guid);
    fclose(fp);
    return rc;
}

int pro_gpt_list(const char *path) {
    pro_gpt_header_t hdr;
    if (pro_gpt_verify(path, &hdr) != 0) return -1;

    FILE *fp = fopen(path, "rb");
    if (!fp) return -1;
    pro_gpt_entry_t entries[PRO_GPT_ENTRIES];
    if (read_at(fp, hdr.part_entries_lba, entries, sizeof(entries)) != 0) {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    printf("GPT Disk: %s (total_lba=%llu, usable=%llu..%llu)\n",
           path,
           (unsigned long long)(hdr.backup_lba + 1ULL),
           (unsigned long long)hdr.first_usable_lba,
           (unsigned long long)hdr.last_usable_lba);
    printf("%-4s %-12s %-12s %-10s %s\n", "NUM", "FIRST_LBA", "LAST_LBA", "TYPE", "LABEL");
    for (int i = 0; i < (int)PRO_GPT_ENTRIES; i++) {
        if (entries[i].first_lba == 0ULL && entries[i].last_lba == 0ULL) continue;
        char name[40];
        pro_get_utf16_name(&entries[i], name, sizeof(name));
        const char *type_s = "data";
        if (memcmp(entries[i].type_guid, PRO_GUID_ESP, 16) == 0) type_s = "esp";
        else if (memcmp(entries[i].type_guid, PRO_GUID_ROOT, 16) == 0) type_s = "root";
        else if (memcmp(entries[i].type_guid, PRO_GUID_SWAP, 16) == 0) type_s = "swap";
        printf("%-4d %-12llu %-12llu %-10s %s\n",
               i + 1,
               (unsigned long long)entries[i].first_lba,
               (unsigned long long)entries[i].last_lba,
               type_s, name);
    }
    return 0;
}
