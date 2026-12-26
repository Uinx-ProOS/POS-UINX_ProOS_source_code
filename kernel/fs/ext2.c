#include "fs/ext2.h"

int ext2_mount(ext2_fs_t *fs, blkdev_t *dev) {
    if (!fs || !dev) return -1;
    uint8_t sec[BLK_SECTOR_SIZE];
    if (blkdev_read_cached(dev, 2, sec) != 0) return -2;

    const ext2_superblock_t *sb = (const ext2_superblock_t *)sec;
    if (sb->magic != EXT2_MAGIC) return -3;

    fs->dev = dev;
    fs->block_size = 1024u << sb->log_block_size;
    fs->inodes_per_group = sb->inodes_per_group;
    fs->blocks_per_group = sb->blocks_per_group;

    uint32_t bgd_lba = (fs->block_size == 1024u) ? 4u : (fs->block_size / 512u);
    if (blkdev_read_cached(dev, bgd_lba, sec) != 0) return -4;
    const ext2_bgd_t *bgd = (const ext2_bgd_t *)sec;
    fs->inode_table_lba = bgd->inode_table * (fs->block_size / 512u);
    fs->mounted = 1;
    return 0;
}

int ext2_read_block(const ext2_fs_t *fs, uint32_t block_no, void *out) {
    if (!fs || !fs->mounted || !out) return -1;
    uint32_t spb = fs->block_size / 512u;
    uint8_t *dst = (uint8_t *)out;
    for (uint32_t s = 0; s < spb; s++) {
        if (blkdev_read_cached(fs->dev, block_no * spb + s, dst + s * 512u) != 0) return -2;
    }
    return 0;
}

int ext2_read_inode(const ext2_fs_t *fs, uint32_t ino, ext2_inode_t *out) {
    if (!fs || !fs->mounted || !out || ino == 0) return -1;
    uint32_t idx = (ino - 1u) % fs->inodes_per_group;
    uint32_t byte_off = idx * 128u;
    uint32_t sec_lba = fs->inode_table_lba + (byte_off / 512u);
    uint32_t sec_off = byte_off % 512u;
    uint8_t sec[BLK_SECTOR_SIZE];
    if (blkdev_read_cached(fs->dev, sec_lba, sec) != 0) return -2;
    const uint8_t *src = sec + sec_off;
    uint8_t *dst = (uint8_t *)out;
    for (uint32_t i = 0; i < (uint32_t)sizeof(ext2_inode_t); i++) dst[i] = src[i];
    return 0;
}
