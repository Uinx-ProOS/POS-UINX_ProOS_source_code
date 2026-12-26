#ifndef PROOS_VFS64_H
#define PROOS_VFS64_H

#include <stdint.h>

#define VFS_MAX_MOUNTS 8
#define VFS_MAX_FDS    64
#define VFS_MAX_NODES  128
#define VFS_NAME_MAX   64
#define VFS_PATH_MAX   256

#define VFS_O_RDONLY   0x0001u
#define VFS_O_WRONLY   0x0002u
#define VFS_O_RDWR     0x0003u
#define VFS_O_CREAT    0x0040u
#define VFS_O_TRUNC    0x0200u
#define VFS_O_APPEND   0x0400u

#define VFS_SEEK_SET   0
#define VFS_SEEK_CUR   1
#define VFS_SEEK_END   2

#define VFS_TYPE_FILE  1u
#define VFS_TYPE_DIR   2u
#define VFS_TYPE_DEV   3u
#define VFS_TYPE_PIPE  4u

typedef struct {
    uint64_t ino;
    uint32_t type;
    uint32_t mode;
    uint64_t size;
} vfs_stat_t;

typedef struct {
    char     name[VFS_NAME_MAX];
    uint64_t ino;
    uint32_t type;
} vfs_dirent_t;

typedef struct vfs_fs_ops {
    const char *fs_name;
    int (*open)(void *ctx, const char *rel_path, uint32_t flags, uint64_t *out_ino);
    int (*read)(void *ctx, uint64_t ino, uint64_t offset, void *buf, uint32_t len);
    int (*write)(void *ctx, uint64_t ino, uint64_t offset, const void *buf, uint32_t len);
    int (*stat)(void *ctx, uint64_t ino, vfs_stat_t *out);
    int (*readdir)(void *ctx, uint64_t dir_ino, uint32_t index, vfs_dirent_t *out);
    int (*unlink)(void *ctx, const char *rel_path);
    int (*mkdir)(void *ctx, const char *rel_path);
} vfs_fs_ops_t;

void vfs64_init(void);
int  vfs64_mount(const char *mount_point, const vfs_fs_ops_t *ops, void *ctx);
int  vfs64_open(const char *path, uint32_t flags);
int  vfs64_close(int fd);
int  vfs64_read(int fd, void *buf, uint32_t len);
int  vfs64_write(int fd, const void *buf, uint32_t len);
int64_t vfs64_lseek(int fd, int64_t offset, int whence);
int  vfs64_stat(const char *path, vfs_stat_t *out);
int  vfs64_readdir(const char *dir_path, uint32_t index, vfs_dirent_t *out);
int  vfs64_unlink(const char *path);
int  vfs64_mkdir(const char *path);

#endif
