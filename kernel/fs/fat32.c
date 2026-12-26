#include "fs/fat32.h"

int fat32_mount(fat32_fs_t *fs, blkdev_t *dev, uint32_t part_lba) {
    if (!fs || !dev) return -1;
    uint8_t sec[BLK_SECTOR_SIZE];
    if (blkdev_read_cached(dev, part_lba, sec) != 0) return -2;
    if (sec[510] != 0x55 || sec[511] != 0xAA) return -3;

    const fat32_bpb_t *bpb = (const fat32_bpb_t *)sec;
    if (bpb->bytes_per_sector != 512 || bpb->sectors_per_cluster == 0 || bpb->fat_size_32 == 0) {
        return -4;
    }

    fs->dev = dev;
    fs->bytes_per_sector = bpb->bytes_per_sector;
    fs->sectors_per_cluster = bpb->sectors_per_cluster;
    fs->fat_lba = part_lba + bpb->reserved_sectors;
    fs->fat_sectors = bpb->fat_size_32;
    fs->data_lba = fs->fat_lba + ((uint32_t)bpb->num_fats * bpb->fat_size_32);
    fs->root_cluster = bpb->root_cluster;
    fs->mounted = 1;
    return 0;
}

uint32_t fat32_cluster_to_lba(const fat32_fs_t *fs, uint32_t cluster) {
    if (!fs || cluster < 2) return 0;
    return fs->data_lba + (cluster - 2u) * fs->sectors_per_cluster;
}

uint32_t fat32_next_cluster(const fat32_fs_t *fs, uint32_t cluster) {
    if (!fs || !fs->mounted || cluster < 2) return 0x0FFFFFFFu;
    uint32_t fat_offset = cluster * 4u;
    uint32_t fat_sec = fs->fat_lba + (fat_offset / 512u);
    uint32_t ent_off = fat_offset % 512u;
    uint8_t sec[BLK_SECTOR_SIZE];
    if (blkdev_read_cached(fs->dev, fat_sec, sec) != 0) return 0x0FFFFFFFu;
    uint32_t val = (uint32_t)sec[ent_off]
                 | ((uint32_t)sec[ent_off + 1] << 8)
                 | ((uint32_t)sec[ent_off + 2] << 16)
                 | ((uint32_t)sec[ent_off + 3] << 24);
    return val & 0x0FFFFFFFu;
}

static char to_up(char c) {
    return (c >= 'a' && c <= 'z') ? (char)(c - 32) : c;
}

int fat32_format_83(const char *name, char out[11]) {
    if (!name || !out) return -1;
    for (int i = 0; i < 11; i++) out[i] = ' ';
    int pos = 0;
    int i = 0;
    while (name[i] && name[i] != '.' && pos < 8) {
        out[pos++] = to_up(name[i++]);
    }
    if (name[i] == '.') {
        i++;
        pos = 8;
        while (name[i] && pos < 11) {
            out[pos++] = to_up(name[i++]);
        }
    }
    return 0;
}

static int eq11(const uint8_t *a, const char *b) {
    for (int i = 0; i < 11; i++) {
        if ((char)a[i] != b[i]) return 0;
    }
    return 1;
}

int fat32_find_in_dir(const fat32_fs_t *fs, uint32_t dir_cluster,
                      const char *name, fat32_dirent_t *out) {
    if (!fs || !fs->mounted || !name || !out) return -1;
    char target[11];
    fat32_format_83(name, target);

    uint32_t cl = dir_cluster ? dir_cluster : fs->root_cluster;
    uint8_t sec[BLK_SECTOR_SIZE];
    for (int guard = 0; guard < 1024 && cl >= 2 && cl < 0x0FFFFFF8u; guard++) {
        uint32_t lba = fat32_cluster_to_lba(fs, cl);
        for (uint32_t s = 0; s < fs->sectors_per_cluster; s++) {
            if (blkdev_read_cached(fs->dev, lba + s, sec) != 0) return -2;
            const fat32_dirent_t *ents = (const fat32_dirent_t *)sec;
            for (int e = 0; e < 16; e++) {
                if (ents[e].name[0] == 0x00) return -3;
                if (ents[e].name[0] == 0xE5 || ents[e].attr == 0x0F) continue;
                if (eq11(ents[e].name, target)) {
                    *out = ents[e];
                    return 0;
                }
            }
        }
        cl = fat32_next_cluster(fs, cl);
    }
    return -3;
}

int fat32_read_file(const fat32_fs_t *fs, const fat32_dirent_t *entry,
                    uint32_t offset, void *out, uint32_t len) {
    if (!fs || !fs->mounted || !entry || !out) return -1;
    if (offset >= entry->file_size) return 0;
    if (offset + len > entry->file_size) len = entry->file_size - offset;

    uint32_t cluster_bytes = fs->sectors_per_cluster * 512u;
    uint32_t skip_clusters = offset / cluster_bytes;
    uint32_t cur_off = offset % cluster_bytes;
    uint32_t cl = ((uint32_t)entry->fst_clus_hi << 16) | entry->fst_clus_lo;

    for (uint32_t i = 0; i < skip_clusters && cl >= 2 && cl < 0x0FFFFFF8u; i++) {
        cl = fat32_next_cluster(fs, cl);
    }

    uint8_t *dst = (uint8_t *)out;
    uint32_t read_total = 0;
    uint8_t sec[BLK_SECTOR_SIZE];

    while (read_total < len && cl >= 2 && cl < 0x0FFFFFF8u) {
        uint32_t lba = fat32_cluster_to_lba(fs, cl);
        for (uint32_t s = 0; s < fs->sectors_per_cluster && read_total < len; s++) {
            if (cur_off >= 512u) { cur_off -= 512u; continue; }
            if (blkdev_read_cached(fs->dev, lba + s, sec) != 0) return -2;
            uint32_t avail = 512u - cur_off;
            uint32_t take = (len - read_total < avail) ? (len - read_total) : avail;
            for (uint32_t k = 0; k < take; k++) dst[read_total + k] = sec[cur_off + k];
            read_total += take;
            cur_off = 0;
        }
        cl = fat32_next_cluster(fs, cl);
    }
    return (int)read_total;
}
