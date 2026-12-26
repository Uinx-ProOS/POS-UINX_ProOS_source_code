/*
 * profs64.c - Persistent Read/Write ProFS filesystem backed by ATA PIO
 * (falls back to in-memory sector cache when no IDE disk is attached)
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../include/ata64.h"
#include "../include/profs64.h"

#define PROFS_SUPER_LBA   1u
#define PROFS_INODE_LBA   2u
#define PROFS_DATA_LBA    6u

static ProfsSuper g_super;
static ProfsInode g_inodes[PROFS_MAX_FILES];
static uint8_t    g_mem_data[PROFS_MAX_FILES][PROFS_FILE_DATA];
static int        g_mounted = 0;

static int fs_streq(const char *a, const char *b) {
    while (*a && *b) { if (*a != *b) return 0; a++; b++; }
    return *a == *b;
}

static void fs_copy_name(char dst[PROFS_NAME_MAX], const char *src) {
    uint32_t i = 0;
    while (i + 1 < PROFS_NAME_MAX && src[i]) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

static void fs_zero(void *p, uint32_t n) {
    uint8_t *b = (uint8_t *)p;
    for (uint32_t i = 0; i < n; i++) b[i] = 0;
}

static void fs_memcpy(void *d, const void *s, uint32_t n) {
    uint8_t *dst = (uint8_t *)d;
    const uint8_t *src = (const uint8_t *)s;
    for (uint32_t i = 0; i < n; i++) dst[i] = src[i];
}

static void flush_meta(void) {
    if (!ata64_present()) return;
    ata64_write_sectors(PROFS_SUPER_LBA, 1, &g_super);
    ata64_write_sectors(PROFS_INODE_LBA, 4, g_inodes);
}

int profs64_format(void) {
    fs_zero(&g_super, sizeof(g_super));
    fs_zero(g_inodes, sizeof(g_inodes));
    fs_zero(g_mem_data, sizeof(g_mem_data));
    g_super.magic = PROFS_MAGIC;
    g_super.version = PROFS_VERSION;
    g_super.file_count = 0;
    g_super.total_sectors = PROFS_DATA_LBA + PROFS_MAX_FILES;
    flush_meta();
    g_mounted = 1;
    return 0;
}

int profs64_mount(void) {
    if (ata64_present()) {
        if (ata64_read_sectors(PROFS_SUPER_LBA, 1, &g_super) == 0 &&
            g_super.magic == PROFS_MAGIC) {
            if (ata64_read_sectors(PROFS_INODE_LBA, 4, g_inodes) == 0) {
                g_mounted = 1;
                return 0;
            }
        }
    }
    return profs64_format();
}

int profs64_create(const char *name, const void *data, uint32_t len) {
    if (!g_mounted) profs64_mount();
    if (!name || !name[0]) return -1;
    if (len > PROFS_FILE_DATA) len = PROFS_FILE_DATA;

    int slot = -1;
    for (int i = 0; i < PROFS_MAX_FILES; i++) {
        if (g_inodes[i].used && fs_streq(g_inodes[i].name, name)) { slot = i; break; }
    }
    if (slot < 0) {
        for (int i = 0; i < PROFS_MAX_FILES; i++) {
            if (!g_inodes[i].used) { slot = i; g_super.file_count++; break; }
        }
    }
    if (slot < 0) return -2;

    fs_copy_name(g_inodes[slot].name, name);
    g_inodes[slot].size = len;
    g_inodes[slot].used = 1;
    g_inodes[slot].start_lba = PROFS_DATA_LBA + (uint32_t)slot;
    g_inodes[slot].sectors = 1;
    fs_zero(g_mem_data[slot], PROFS_FILE_DATA);
    if (data && len > 0) fs_memcpy(g_mem_data[slot], data, len);

    if (ata64_present()) {
        ata64_write_sectors(g_inodes[slot].start_lba, 1, g_mem_data[slot]);
        flush_meta();
    }
    return 0;
}

int profs64_read(const char *name, void *out_buf, uint32_t max_len) {
    if (!g_mounted || !name || !out_buf) return -1;
    for (int i = 0; i < PROFS_MAX_FILES; i++) {
        if (g_inodes[i].used && fs_streq(g_inodes[i].name, name)) {
            if (ata64_present()) {
                ata64_read_sectors(g_inodes[i].start_lba, 1, g_mem_data[i]);
            }
            uint32_t n = g_inodes[i].size < max_len ? g_inodes[i].size : max_len;
            fs_memcpy(out_buf, g_mem_data[i], n);
            return (int)n;
        }
    }
    return -1;
}

int profs64_unlink(const char *name) {
    if (!g_mounted || !name) return -1;
    for (int i = 0; i < PROFS_MAX_FILES; i++) {
        if (g_inodes[i].used && fs_streq(g_inodes[i].name, name)) {
            fs_zero(&g_inodes[i], sizeof(ProfsInode));
            fs_zero(g_mem_data[i], PROFS_FILE_DATA);
            if (g_super.file_count > 0) g_super.file_count--;
            flush_meta();
            return 0;
        }
    }
    return -1;
}

int profs64_list(void (*cb)(const char *name, uint32_t size)) {
    if (!g_mounted || !cb) return 0;
    int count = 0;
    for (int i = 0; i < PROFS_MAX_FILES; i++) {
        if (g_inodes[i].used) {
            cb(g_inodes[i].name, g_inodes[i].size);
            count++;
        }
    }
    return count;
}
