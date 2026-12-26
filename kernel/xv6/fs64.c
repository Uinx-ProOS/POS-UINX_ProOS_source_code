#include "xv6/fs64.h"
#include <string.h>

static uint32_t iblock(uint16_t i, const xv6_superblock_t *sb) {
    return (uint32_t)i / XV6FS_IPB + sb->inodestart;
}

static uint32_t bblock(uint32_t b, const xv6_superblock_t *sb) {
    return b / (BIO_BSIZE * 8u) + sb->bmapstart;
}

static uint32_t balloc(xv6_fs_t *fs) {
    for (uint32_t b = 0; b < fs->sb.size; b += BIO_BSIZE * 8u) {
        bio_buf_t *bp = bio64_read(fs->bc, fs->dev, bblock(b, &fs->sb));
        if (!bp) return 0;
        for (uint32_t bi = 0; bi < BIO_BSIZE * 8u && b + bi < fs->sb.size; bi++) {
            uint8_t m = (uint8_t)(1u << (bi % 8u));
            if ((bp->data[bi / 8u] & m) == 0) {
                bp->data[bi / 8u] |= m;
                if (fs->lg) log64_write(fs->lg, bp);
                else bio64_write(fs->bc, bp);
                bio64_relse(fs->bc, bp);
                bio_buf_t *zb = bio64_read(fs->bc, fs->dev, b + bi);
                if (zb) {
                    memset(zb->data, 0, BIO_BSIZE);
                    if (fs->lg) log64_write(fs->lg, zb);
                    else bio64_write(fs->bc, zb);
                    bio64_relse(fs->bc, zb);
                }
                return b + bi;
            }
        }
        bio64_relse(fs->bc, bp);
    }
    return 0;
}

int xv6_mkfs(bio_cache_t *bc, uint32_t dev, uint32_t total_blocks, uint32_t ninodes, uint32_t nlog) {
    if (!bc || total_blocks < 32u || ninodes < 4u || nlog < 2u) return -1;
    uint32_t ninodeblocks = (ninodes / XV6FS_IPB) + 1u;
    uint32_t nbitmap = (total_blocks / (BIO_BSIZE * 8u)) + 1u;
    uint32_t nmeta = 2u + nlog + ninodeblocks + nbitmap;
    if (nmeta >= total_blocks) return -2;

    for (uint32_t i = 0; i < total_blocks; i++) {
        bio_buf_t *b = bio64_read(bc, dev, i);
        if (!b) return -3;
        memset(b->data, 0, BIO_BSIZE);
        bio64_write(bc, b);
        bio64_relse(bc, b);
    }

    xv6_superblock_t sb;
    sb.magic = XV6FS_MAGIC;
    sb.size = total_blocks;
    sb.nblocks = total_blocks - nmeta;
    sb.ninodes = ninodes;
    sb.nlog = nlog;
    sb.logstart = 2u;
    sb.inodestart = 2u + nlog;
    sb.bmapstart = 2u + nlog + ninodeblocks;

    bio_buf_t *sbp = bio64_read(bc, dev, 1u);
    if (!sbp) return -4;
    memcpy(sbp->data, &sb, sizeof(sb));
    bio64_write(bc, sbp);
    bio64_relse(bc, sbp);

    bio_buf_t *bm = bio64_read(bc, dev, sb.bmapstart);
    if (!bm) return -5;
    for (uint32_t i = 0; i < nmeta; i++) {
        bm->data[i / 8u] |= (uint8_t)(1u << (i % 8u));
    }
    bio64_write(bc, bm);
    bio64_relse(bc, bm);

    xv6_fs_t tmp;
    tmp.bc = bc; tmp.lg = 0; tmp.dev = dev; tmp.sb = sb;
    xv6_dinode_t root;
    memset(&root, 0, sizeof(root));
    root.type = XV6FS_T_DIR;
    root.nlink = 1;
    xv6_write_dinode(&tmp, XV6FS_ROOTINO, &root);
    xv6_dirlink(&tmp, XV6FS_ROOTINO, ".", XV6FS_ROOTINO);
    xv6_dirlink(&tmp, XV6FS_ROOTINO, "..", XV6FS_ROOTINO);
    return 0;
}

int xv6_fs_mount(xv6_fs_t *fs, bio_cache_t *bc, log64_t *lg, uint32_t dev) {
    if (!fs || !bc) return -1;
    bio_buf_t *bp = bio64_read(bc, dev, 1u);
    if (!bp) return -2;
    memcpy(&fs->sb, bp->data, sizeof(fs->sb));
    bio64_relse(bc, bp);
    if (fs->sb.magic != XV6FS_MAGIC) return -3;
    fs->bc = bc;
    fs->lg = lg;
    fs->dev = dev;
    if (lg) log64_init(lg, bc, dev, fs->sb.logstart, fs->sb.nlog);
    return 0;
}

int xv6_read_dinode(xv6_fs_t *fs, uint16_t inum, xv6_dinode_t *out) {
    if (!fs || !out || inum == 0 || inum >= fs->sb.ninodes) return -1;
    bio_buf_t *bp = bio64_read(fs->bc, fs->dev, iblock(inum, &fs->sb));
    if (!bp) return -2;
    xv6_dinode_t *dip = ((xv6_dinode_t *)bp->data) + (inum % XV6FS_IPB);
    *out = *dip;
    bio64_relse(fs->bc, bp);
    return 0;
}

int xv6_write_dinode(xv6_fs_t *fs, uint16_t inum, const xv6_dinode_t *in) {
    if (!fs || !in || inum == 0 || inum >= fs->sb.ninodes) return -1;
    bio_buf_t *bp = bio64_read(fs->bc, fs->dev, iblock(inum, &fs->sb));
    if (!bp) return -2;
    xv6_dinode_t *dip = ((xv6_dinode_t *)bp->data) + (inum % XV6FS_IPB);
    *dip = *in;
    if (fs->lg) log64_write(fs->lg, bp);
    else bio64_write(fs->bc, bp);
    bio64_relse(fs->bc, bp);
    return 0;
}

int xv6_ialloc(xv6_fs_t *fs, uint16_t type, uint16_t *out_inum) {
    if (!fs || !out_inum) return -1;
    for (uint16_t inum = 1; inum < fs->sb.ninodes; inum++) {
        xv6_dinode_t di;
        if (xv6_read_dinode(fs, inum, &di) != 0) return -2;
        if (di.type == 0) {
            memset(&di, 0, sizeof(di));
            di.type = type;
            di.nlink = 1;
            xv6_write_dinode(fs, inum, &di);
            *out_inum = inum;
            return 0;
        }
    }
    return -3;
}

static uint32_t bmap(xv6_fs_t *fs, xv6_dinode_t *di, uint32_t bn, int alloc) {
    if (bn < XV6FS_NDIRECT) {
        uint32_t addr = di->addrs[bn];
        if (addr == 0 && alloc) {
            addr = balloc(fs);
            di->addrs[bn] = addr;
        }
        return addr;
    }
    bn -= XV6FS_NDIRECT;
    uint32_t nin = BIO_BSIZE / 4u;
    if (bn < nin) {
        uint32_t ind = di->addrs[XV6FS_NDIRECT];
        if (ind == 0 && alloc) {
            ind = balloc(fs);
            di->addrs[XV6FS_NDIRECT] = ind;
        }
        if (ind == 0) return 0;
        bio_buf_t *bp = bio64_read(fs->bc, fs->dev, ind);
        if (!bp) return 0;
        uint32_t *a = (uint32_t *)bp->data;
        uint32_t addr = a[bn];
        if (addr == 0 && alloc) {
            addr = balloc(fs);
            a[bn] = addr;
            if (fs->lg) log64_write(fs->lg, bp);
            else bio64_write(fs->bc, bp);
        }
        bio64_relse(fs->bc, bp);
        return addr;
    }
    return 0;
}

int xv6_readi(xv6_fs_t *fs, uint16_t inum, uint32_t off, void *dst, uint32_t n) {
    xv6_dinode_t di;
    if (xv6_read_dinode(fs, inum, &di) != 0) return -1;
    if (off > di.size || off + n < off) return -1;
    if (off + n > di.size) n = di.size - off;

    uint8_t *out = (uint8_t *)dst;
    uint32_t tot = 0;
    while (tot < n) {
        uint32_t addr = bmap(fs, &di, off / BIO_BSIZE, 0);
        if (addr == 0) break;
        bio_buf_t *bp = bio64_read(fs->bc, fs->dev, addr);
        if (!bp) break;
        uint32_t m = BIO_BSIZE - (off % BIO_BSIZE);
        if (n - tot < m) m = n - tot;
        memcpy(out + tot, bp->data + (off % BIO_BSIZE), m);
        bio64_relse(fs->bc, bp);
        tot += m;
        off += m;
    }
    return (int)tot;
}

int xv6_writei(xv6_fs_t *fs, uint16_t inum, uint32_t off, const void *src, uint32_t n) {
    xv6_dinode_t di;
    if (xv6_read_dinode(fs, inum, &di) != 0) return -1;
    const uint8_t *in = (const uint8_t *)src;
    uint32_t tot = 0;
    while (tot < n) {
        uint32_t addr = bmap(fs, &di, off / BIO_BSIZE, 1);
        if (addr == 0) break;
        bio_buf_t *bp = bio64_read(fs->bc, fs->dev, addr);
        if (!bp) break;
        uint32_t m = BIO_BSIZE - (off % BIO_BSIZE);
        if (n - tot < m) m = n - tot;
        memcpy(bp->data + (off % BIO_BSIZE), in + tot, m);
        if (fs->lg) log64_write(fs->lg, bp);
        else bio64_write(fs->bc, bp);
        bio64_relse(fs->bc, bp);
        tot += m;
        off += m;
    }
    if (off > di.size) di.size = off;
    xv6_write_dinode(fs, inum, &di);
    return (int)tot;
}

int xv6_dirlookup(xv6_fs_t *fs, uint16_t dir_inum, const char *name, uint16_t *out_inum) {
    xv6_dinode_t di;
    if (xv6_read_dinode(fs, dir_inum, &di) != 0 || di.type != XV6FS_T_DIR) return -1;
    for (uint32_t off = 0; off < di.size; off += (uint32_t)sizeof(xv6_dirent_t)) {
        xv6_dirent_t de;
        if (xv6_readi(fs, dir_inum, off, &de, (uint32_t)sizeof(de)) != (int)sizeof(de)) break;
        if (de.inum == 0) continue;
        if (strncmp(name, de.name, XV6FS_DIRSIZ) == 0) {
            if (out_inum) *out_inum = de.inum;
            return 0;
        }
    }
    return -2;
}

int xv6_dirlink(xv6_fs_t *fs, uint16_t dir_inum, const char *name, uint16_t inum) {
    uint16_t existing = 0;
    if (xv6_dirlookup(fs, dir_inum, name, &existing) == 0) return -1;
    xv6_dinode_t di;
    if (xv6_read_dinode(fs, dir_inum, &di) != 0 || di.type != XV6FS_T_DIR) return -2;

    uint32_t off = 0;
    xv6_dirent_t de;
    for (off = 0; off < di.size; off += (uint32_t)sizeof(de)) {
        if (xv6_readi(fs, dir_inum, off, &de, (uint32_t)sizeof(de)) != (int)sizeof(de)) break;
        if (de.inum == 0) break;
    }
    memset(&de, 0, sizeof(de));
    de.inum = inum;
    size_t nlen = strlen(name);
    if (nlen > XV6FS_DIRSIZ) nlen = XV6FS_DIRSIZ;
    memcpy(de.name, name, nlen);
    return (xv6_writei(fs, dir_inum, off, &de, (uint32_t)sizeof(de)) == (int)sizeof(de)) ? 0 : -3;
}

static const char *skipelem(const char *path, char name[XV6FS_DIRSIZ + 1]) {
    while (*path == '/') path++;
    if (*path == '\0') return 0;
    const char *s = path;
    while (*path != '/' && *path != '\0') path++;
    size_t len = (size_t)(path - s);
    if (len > XV6FS_DIRSIZ) len = XV6FS_DIRSIZ;
    memcpy(name, s, len);
    name[len] = '\0';
    while (*path == '/') path++;
    return path;
}

int xv6_namei(xv6_fs_t *fs, const char *path, uint16_t *out_inum) {
    if (!fs || !path || !out_inum) return -1;
    uint16_t cur = XV6FS_ROOTINO;
    char name[XV6FS_DIRSIZ + 1];
    while ((path = skipelem(path, name)) != 0) {
        uint16_t next = 0;
        if (xv6_dirlookup(fs, cur, name, &next) != 0) return -2;
        cur = next;
    }
    *out_inum = cur;
    return 0;
}
