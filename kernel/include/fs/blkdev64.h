#ifndef PROOS_BLKDEV64_H
#define PROOS_BLKDEV64_H

#include <stdint.h>

#define BLK_SECTOR_SIZE 512u
#define BLK_MAX_DEVS    8
#define BLK_CACHE_LINES 32

typedef struct blkdev {
    char     name[16];
    uint64_t sector_count;
    uint32_t sector_size;
    int      read_only;
    void    *priv;
    int (*read)(struct blkdev *dev, uint64_t lba, uint32_t count, void *buf);
    int (*write)(struct blkdev *dev, uint64_t lba, uint32_t count, const void *buf);
} blkdev_t;

void      blkdev_init(void);
int       blkdev_register(blkdev_t *dev);
blkdev_t *blkdev_find(const char *name);
int       blkdev_read_cached(blkdev_t *dev, uint64_t lba, void *out_sector);
int       blkdev_write_cached(blkdev_t *dev, uint64_t lba, const void *in_sector);
void      blkdev_flush_cache(blkdev_t *dev);

int       ramdisk64_init(void *backing_mem, uint64_t size_bytes);
blkdev_t *ramdisk64_get(void);

#endif
