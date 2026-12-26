#ifndef PROOS_EXT2_H
#define PROOS_EXT2_H

#include <stdint.h>
#include "fs/blkdev64.h"

#define EXT2_MAGIC 0xEF53u

typedef struct __attribute__((packed)) {
    uint32_t inodes_count;
    uint32_t blocks_count;
    uint32_t r_blocks_count;
    uint32_t free_blocks_count;
    uint32_t free_inodes_count;
    uint32_t first_data_block;
    uint32_t log_block_size;
    uint32_t log_frag_size;
    uint32_t blocks_per_group;
    uint32_t frags_per_group;
    uint32_t inodes_per_group;
    uint32_t mtime;
    uint32_t wtime;
    uint16_t mnt_count;
    uint16_t max_mnt_count;
    uint16_t magic;
    uint16_t state;
    uint16_t errors;
    uint16_t minor_rev_level;
    uint32_t lastcheck;
    uint32_t checkinterval;
    uint32_t creator_os;
    uint32_t rev_level;
    uint16_t def_resuid;
    uint16_t def_resgid;
} ext2_superblock_t;

typedef struct __attribute__((packed)) {
    uint32_t block_bitmap;
    uint32_t inode_bitmap;
    uint32_t inode_table;
    uint16_t free_blocks_count;
    uint16_t free_inodes_count;
    uint16_t used_dirs_count;
    uint16_t pad;
    uint8_t  reserved[12];
} ext2_bgd_t;

typedef struct __attribute__((packed)) {
    uint16_t mode;
    uint16_t uid;
    uint32_t size;
    uint32_t atime;
    uint32_t ctime;
    uint32_t mtime;
    uint32_t dtime;
    uint16_t gid;
    uint16_t links_count;
    uint32_t blocks;
    uint32_t flags;
    uint32_t osd1;
    uint32_t block[15];
} ext2_inode_t;

typedef struct {
    blkdev_t *dev;
    uint32_t  block_size;
    uint32_t  inodes_per_group;
    uint32_t  blocks_per_group;
    uint32_t  inode_table_lba;
    int       mounted;
} ext2_fs_t;

int ext2_mount(ext2_fs_t *fs, blkdev_t *dev);
int ext2_read_inode(const ext2_fs_t *fs, uint32_t ino, ext2_inode_t *out);
int ext2_read_block(const ext2_fs_t *fs, uint32_t block_no, void *out);

#endif
