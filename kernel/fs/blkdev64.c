#include "fs/blkdev64.h"

typedef struct {
    blkdev_t *dev;
    uint64_t  lba;
    uint8_t   data[BLK_SECTOR_SIZE];
    uint8_t   valid;
    uint8_t   dirty;
    uint32_t  age;
} blk_cache_line_t;

static blkdev_t *g_devs[BLK_MAX_DEVS];
static int g_dev_count = 0;
static blk_cache_line_t g_cache[BLK_CACHE_LINES];
static uint32_t g_clock = 1;

static blkdev_t g_ramdisk;
static uint8_t *g_ramdisk_mem = 0;
static uint64_t g_ramdisk_sectors = 0;

static void b_zero(void *p, uint64_t n) {
    uint8_t *d = (uint8_t *)p;
    for (uint64_t i = 0; i < n; i++) d[i] = 0;
}

static void b_copy(void *dst, const void *src, uint64_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (uint64_t i = 0; i < n; i++) d[i] = s[i];
}

static int b_streq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a != *b) return 0;
        a++; b++;
    }
    return *a == *b;
}

void blkdev_init(void) {
    b_zero(g_devs, sizeof(g_devs));
    b_zero(g_cache, sizeof(g_cache));
    g_dev_count = 0;
    g_clock = 1;
}

int blkdev_register(blkdev_t *dev) {
    if (!dev || !dev->read || g_dev_count >= BLK_MAX_DEVS) return -1;
    if (dev->sector_size == 0) dev->sector_size = BLK_SECTOR_SIZE;
    g_devs[g_dev_count++] = dev;
    return 0;
}

blkdev_t *blkdev_find(const char *name) {
    if (!name) return 0;
    for (int i = 0; i < g_dev_count; i++) {
        if (b_streq(g_devs[i]->name, name)) return g_devs[i];
    }
    return 0;
}

static blk_cache_line_t *cache_pick_victim(void) {
    int oldest = 0;
    uint32_t min_age = 0xFFFFFFFFu;
    for (int i = 0; i < BLK_CACHE_LINES; i++) {
        if (!g_cache[i].valid) return &g_cache[i];
        if (g_cache[i].age < min_age) {
            min_age = g_cache[i].age;
            oldest = i;
        }
    }
    blk_cache_line_t *v = &g_cache[oldest];
    if (v->dirty && v->dev && v->dev->write) {
        v->dev->write(v->dev, v->lba, 1, v->data);
        v->dirty = 0;
    }
    return v;
}

int blkdev_read_cached(blkdev_t *dev, uint64_t lba, void *out_sector) {
    if (!dev || !out_sector || lba >= dev->sector_count) return -1;
    for (int i = 0; i < BLK_CACHE_LINES; i++) {
        if (g_cache[i].valid && g_cache[i].dev == dev && g_cache[i].lba == lba) {
            g_cache[i].age = g_clock++;
            b_copy(out_sector, g_cache[i].data, BLK_SECTOR_SIZE);
            return 0;
        }
    }
    blk_cache_line_t *line = cache_pick_victim();
    if (dev->read(dev, lba, 1, line->data) != 0) return -2;
    line->dev = dev;
    line->lba = lba;
    line->valid = 1;
    line->dirty = 0;
    line->age = g_clock++;
    b_copy(out_sector, line->data, BLK_SECTOR_SIZE);
    return 0;
}

int blkdev_write_cached(blkdev_t *dev, uint64_t lba, const void *in_sector) {
    if (!dev || !in_sector || dev->read_only || !dev->write || lba >= dev->sector_count) {
        return -1;
    }
    for (int i = 0; i < BLK_CACHE_LINES; i++) {
        if (g_cache[i].valid && g_cache[i].dev == dev && g_cache[i].lba == lba) {
            b_copy(g_cache[i].data, in_sector, BLK_SECTOR_SIZE);
            g_cache[i].dirty = 1;
            g_cache[i].age = g_clock++;
            return 0;
        }
    }
    blk_cache_line_t *line = cache_pick_victim();
    b_copy(line->data, in_sector, BLK_SECTOR_SIZE);
    line->dev = dev;
    line->lba = lba;
    line->valid = 1;
    line->dirty = 1;
    line->age = g_clock++;
    return 0;
}

void blkdev_flush_cache(blkdev_t *dev) {
    for (int i = 0; i < BLK_CACHE_LINES; i++) {
        if (g_cache[i].valid && g_cache[i].dirty && (!dev || g_cache[i].dev == dev)) {
            if (g_cache[i].dev && g_cache[i].dev->write) {
                g_cache[i].dev->write(g_cache[i].dev, g_cache[i].lba, 1, g_cache[i].data);
            }
            g_cache[i].dirty = 0;
        }
    }
}

static int ramdisk_read(blkdev_t *dev, uint64_t lba, uint32_t count, void *buf) {
    (void)dev;
    if (!g_ramdisk_mem || lba + count > g_ramdisk_sectors) return -1;
    b_copy(buf, g_ramdisk_mem + lba * BLK_SECTOR_SIZE, (uint64_t)count * BLK_SECTOR_SIZE);
    return 0;
}

static int ramdisk_write(blkdev_t *dev, uint64_t lba, uint32_t count, const void *buf) {
    (void)dev;
    if (!g_ramdisk_mem || lba + count > g_ramdisk_sectors) return -1;
    b_copy(g_ramdisk_mem + lba * BLK_SECTOR_SIZE, buf, (uint64_t)count * BLK_SECTOR_SIZE);
    return 0;
}

int ramdisk64_init(void *backing_mem, uint64_t size_bytes) {
    if (!backing_mem || size_bytes < BLK_SECTOR_SIZE) return -1;
    g_ramdisk_mem = (uint8_t *)backing_mem;
    g_ramdisk_sectors = size_bytes / BLK_SECTOR_SIZE;
    b_zero(&g_ramdisk, sizeof(g_ramdisk));
    const char *n = "ram0";
    for (int i = 0; n[i]; i++) g_ramdisk.name[i] = n[i];
    g_ramdisk.sector_count = g_ramdisk_sectors;
    g_ramdisk.sector_size = BLK_SECTOR_SIZE;
    g_ramdisk.read = ramdisk_read;
    g_ramdisk.write = ramdisk_write;
    return blkdev_register(&g_ramdisk);
}

blkdev_t *ramdisk64_get(void) {
    return g_ramdisk_mem ? &g_ramdisk : 0;
}
