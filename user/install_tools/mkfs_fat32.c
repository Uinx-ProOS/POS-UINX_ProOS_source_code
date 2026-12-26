/*
 * ProOS mkfs.fat32 - Real FAT32 Filesystem Formatter
 * License: GNU GPL v3.0 (GPL-3.0-or-later)
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

static void copy_label11(uint8_t dst[11], const char *src) {
    memset(dst, ' ', 11);
    for (size_t i = 0; i < 11 && src && src[i] != '\0'; i++) {
        dst[i] = (uint8_t)src[i];
    }
}

int main(int argc, char **argv) {
    const char *target = NULL;
    const char *label = "PROOS_EFI";
    uint64_t size_mb = 64ULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-L") == 0 && i + 1 < argc) {
            label = argv[++i];
        } else if (strcmp(argv[i], "--size-mb") == 0 && i + 1 < argc) {
            size_mb = (uint64_t)strtoull(argv[++i], NULL, 10);
        } else if (argv[i][0] != '-') {
            target = argv[i];
        }
    }
    if (!target) {
        fprintf(stderr, "Usage: mkfs.fat32 [-L LABEL] [--size-mb N] <partition_or_image>\n");
        return 2;
    }

    uint32_t total_sectors = (uint32_t)(size_mb * 2048ULL);
    uint16_t reserved = 32U;
    uint8_t  num_fats = 2U;
    uint8_t  sec_per_clus = 1U;
    uint32_t fat_sz = (total_sectors / 128U) + 1U;

    FILE *fp = fopen(target, "r+b");
    if (!fp) fp = fopen(target, "w+b");
    if (!fp) { perror("mkfs.fat32"); return 1; }

    uint8_t bs[512];
    memset(bs, 0, sizeof(bs));
    bs[0] = 0xEB; bs[1] = 0x58; bs[2] = 0x90;
    memcpy(bs + 3, "PROOSFAT", 8);
    put16(bs + 11, 512U);
    bs[13] = sec_per_clus;
    put16(bs + 14, reserved);
    bs[16] = num_fats;
    bs[21] = 0xF8;
    put32(bs + 32, total_sectors);
    put32(bs + 36, fat_sz);
    put32(bs + 44, 2U); /* Root dir cluster */
    put16(bs + 48, 1U); /* FSInfo sector */
    put16(bs + 50, 6U); /* Backup boot sector */
    bs[64] = 0x80;
    bs[66] = 0x29;
    put32(bs + 67, 0x20261226U);
    copy_label11(bs + 71, label);
    memcpy(bs + 82, "FAT32   ", 8);
    bs[510] = 0x55; bs[511] = 0xAA;

    uint8_t fsinfo[512];
    memset(fsinfo, 0, sizeof(fsinfo));
    put32(fsinfo + 0,   0x41615252U);
    put32(fsinfo + 484, 0x61417272U);
    put32(fsinfo + 488, total_sectors - reserved - num_fats * fat_sz);
    put32(fsinfo + 492, 3U);
    put32(fsinfo + 508, 0xAA550000U);

    fseek(fp, 0L, SEEK_SET);
    fwrite(bs, 1, 512, fp);
    fseek(fp, 512L, SEEK_SET);
    fwrite(fsinfo, 1, 512, fp);
    fseek(fp, 6L * 512L, SEEK_SET);
    fwrite(bs, 1, 512, fp);

    /* Initialize FAT1 and FAT2 entry 0, 1, 2 (root dir EOC) */
    uint8_t fat_head[12];
    memset(fat_head, 0, sizeof(fat_head));
    put32(fat_head + 0, 0x0FFFFFF8U);
    put32(fat_head + 4, 0x0FFFFFFFU);
    put32(fat_head + 8, 0x0FFFFFFFU);

    fseek(fp, (long)reserved * 512L, SEEK_SET);
    fwrite(fat_head, 1, sizeof(fat_head), fp);
    fseek(fp, (long)(reserved + fat_sz) * 512L, SEEK_SET);
    fwrite(fat_head, 1, sizeof(fat_head), fp);

    /* Extend image file to full size */
    uint8_t zero = 0;
    fseek(fp, (long)total_sectors * 512L - 1L, SEEK_SET);
    fwrite(&zero, 1, 1, fp);
    fclose(fp);

    printf("mkfs.fat32: formatted %s (label=%s, sectors=%u, fat_sz=%u)\n",
           target, label, total_sectors, fat_sz);
    return 0;
}
