#ifndef PROOS_XV6_FS64_H
#define PROOS_XV6_FS64_H

#include <stdint.h>
#include "xv6/bio64.h"
#include "xv6/log64.h"

#define XV6FS_MAGIC      0x36565850u /* "PXV6" */
#define XV6FS_ROOTINO    1u
#define XV6FS_NDIRECT    12u
#define XV6FS_DIRSIZ     14u
#define XV6FS_T_DIR      1u
#define XV6FS_T_FILE     2u
#define XV6FS_T_DEV      3u

typedef struct {
    uint32_t magic;
    uint32_t size;
    uint32_t nblocks;
    uint32_t ninodes;
    uint32_t nlog;
    uint32_t logstart;
    uint32_t inodestart;
    uint32_t bmapstart;
} xv6_superblock_t;

typedef struct {
    uint16_t type;
    uint16_t major;
    uint16_t minor;
    uint16_t nlink;
    uint32_t size;
    uint32_t addrs[XV6FS_NDIRECT + 1u];
} xv6_dinode_t;

typedef struct {
    uint16_t inum;
    char     name[XV6FS_DIRSIZ];
} xv6_dirent_t;

#define XV6FS_IPB (BIO_BSIZE / (uint32_t)sizeof(xv6_dinode_t))

typedef struct {
    bio_cache_t     *bc;
    log64_t         *lg;
    uint32_t         dev;
    xv6_superblock_t sb;
} xv6_fs_t;

int xv6_mkfs(bio_cache_t *bc, uint32_t dev, uint32_t total_blocks, uint32_t ninodes, uint32_t nlog);
int xv6_fs_mount(xv6_fs_t *fs, bio_cache_t *bc, log64_t *lg, uint32_t dev);
int xv6_ialloc(xv6_fs_t *fs, uint16_t type, uint16_t *out_inum);
int xv6_read_dinode(xv6_fs_t *fs, uint16_t inum, xv6_dinode_t *out);
int xv6_write_dinode(xv6_fs_t *fs, uint16_t inum, const xv6_dinode_t *in);
int xv6_readi(xv6_fs_t *fs, uint16_t inum, uint32_t off, void *dst, uint32_t n);
int xv6_writei(xv6_fs_t *fs, uint16_t inum, uint32_t off, const void *src, uint32_t n);
int xv6_dirlink(xv6_fs_t *fs, uint16_t dir_inum, const char *name, uint16_t inum);
int xv6_dirlookup(xv6_fs_t *fs, uint16_t dir_inum, const char *name, uint16_t *out_inum);
int xv6_namei(xv6_fs_t *fs, const char *path, uint16_t *out_inum);

#endif
