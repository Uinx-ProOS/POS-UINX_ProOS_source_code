/*
 * ProOS mkfs.ext2 - Real Minimal ext2 Filesystem Formatter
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

int main(int argc, char **argv) {
    const char *target = NULL;
    const char *label = "ProOS-Root";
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
        fprintf(stderr, "Usage: mkfs.ext2 [-L LABEL] [--size-mb N] <partition_or_image>\n");
        return 2;
    }

    uint32_t block_size = 1024U;
    uint32_t blocks_count = (uint32_t)((size_mb * 1024ULL * 1024ULL) / block_size);
    uint32_t inodes_count = 4096U;
    uint32_t reserved_blocks = blocks_count / 20U;

    FILE *fp = fopen(target, "r+b");
    if (!fp) fp = fopen(target, "w+b");
    if (!fp) { perror("mkfs.ext2"); return 1; }

    /* ext2 superblock at byte offset 1024 (block 1) */
    uint8_t sb[1024];
    memset(sb, 0, sizeof(sb));
    put32(sb + 0,   inodes_count);
    put32(sb + 4,   blocks_count);
    put32(sb + 8,   reserved_blocks);
    put32(sb + 12,  blocks_count - 128U);
    put32(sb + 16,  inodes_count - 11U);
    put32(sb + 20,  1U);          /* s_first_data_block */
    put32(sb + 24,  0U);          /* s_log_block_size = 0 => 1024B */
    put32(sb + 28,  0U);          /* s_log_frag_size */
    put32(sb + 32,  8192U);       /* s_blocks_per_group */
    put32(sb + 36,  8192U);       /* s_frags_per_group */
    put32(sb + 40,  inodes_count);/* s_inodes_per_group */
    put16(sb + 56,  0xEF53U);     /* EXT2_SUPER_MAGIC */
    put16(sb + 58,  1U);          /* s_state = clean */
    put16(sb + 60,  1U);          /* s_errors = continue */
    put32(sb + 76,  1U);          /* s_rev_level = dynamic */
    put32(sb + 84,  11U);         /* s_first_ino */
    put16(sb + 88,  128U);        /* s_inode_size */
    strncpy((char *)(sb + 120), label, 15);

    /* Block group descriptor at block 2 (offset 2048) */
    uint8_t gd[32];
    memset(gd, 0, sizeof(gd));
    put32(gd + 0,  3U); /* block bitmap */
    put32(gd + 4,  4U); /* inode bitmap */
    put32(gd + 8,  5U); /* inode table */
    put16(gd + 12, 1000U);
    put16(gd + 14, 4085U);
    put16(gd + 16, 1U);

    fseek(fp, 1024L, SEEK_SET);
    fwrite(sb, 1, sizeof(sb), fp);
    fseek(fp, 2048L, SEEK_SET);
    fwrite(gd, 1, sizeof(gd), fp);

    /* Root inode #2 directory entry placeholder (offset: 5*1024 + 128) */
    uint8_t inode2[128];
    memset(inode2, 0, sizeof(inode2));
    put16(inode2 + 0, 0x41EDU); /* S_IFDIR | 0755 */
    put32(inode2 + 4, 1024U);   /* i_size */
    put16(inode2 + 26, 2U);     /* i_links_count */
    put32(inode2 + 28, 2U);     /* i_blocks (512B units) */
    put32(inode2 + 40, 20U);    /* i_block[0] */
    fseek(fp, 5L * 1024L + 128L, SEEK_SET);
    fwrite(inode2, 1, sizeof(inode2), fp);

    uint8_t zero = 0;
    fseek(fp, (long)blocks_count * 1024L - 1L, SEEK_SET);
    fwrite(&zero, 1, 1, fp);
    fclose(fp);

    printf("mkfs.ext2: formatted %s (label=%s, magic=0xEF53, blocks=%u, inodes=%u)\n",
           target, label, blocks_count, inodes_count);
    return 0;
}
