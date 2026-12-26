#ifndef PROOS_FAT32_H
#define PROOS_FAT32_H

#include <stdint.h>
#include "fs/blkdev64.h"

typedef struct __attribute__((packed)) {
    uint8_t  jmp[3];
    uint8_t  oem[8];
    uint16_t bytes_per_sector;
    uint8_t  sectors_per_cluster;
    uint16_t reserved_sectors;
    uint8_t  num_fats;
    uint16_t root_entry_count;
    uint16_t total_sectors_16;
    uint8_t  media;
    uint16_t fat_size_16;
    uint16_t sectors_per_track;
    uint16_t num_heads;
    uint32_t hidden_sectors;
    uint32_t total_sectors_32;
    uint32_t fat_size_32;
    uint16_t ext_flags;
    uint16_t fs_version;
    uint32_t root_cluster;
    uint16_t fs_info;
    uint16_t backup_boot_sector;
} fat32_bpb_t;

typedef struct __attribute__((packed)) {
    uint8_t  name[11];
    uint8_t  attr;
    uint8_t  nt_res;
    uint8_t  crt_time_tenth;
    uint16_t crt_time;
    uint16_t crt_date;
    uint16_t lst_acc_date;
    uint16_t fst_clus_hi;
    uint16_t wrt_time;
    uint16_t wrt_date;
    uint16_t fst_clus_lo;
    uint32_t file_size;
} fat32_dirent_t;

typedef struct {
    blkdev_t *dev;
    uint32_t  bytes_per_sector;
    uint32_t  sectors_per_cluster;
    uint32_t  fat_lba;
    uint32_t  data_lba;
    uint32_t  root_cluster;
    uint32_t  fat_sectors;
    int       mounted;
} fat32_fs_t;

int      fat32_mount(fat32_fs_t *fs, blkdev_t *dev, uint32_t part_lba);
uint32_t fat32_cluster_to_lba(const fat32_fs_t *fs, uint32_t cluster);
uint32_t fat32_next_cluster(const fat32_fs_t *fs, uint32_t cluster);
int      fat32_format_83(const char *name, char out[11]);
int      fat32_find_in_dir(const fat32_fs_t *fs, uint32_t dir_cluster,
                           const char *name, fat32_dirent_t *out);
int      fat32_read_file(const fat32_fs_t *fs, const fat32_dirent_t *entry,
                         uint32_t offset, void *out, uint32_t len);

#endif
