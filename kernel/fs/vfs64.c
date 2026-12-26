#include "fs/vfs64.h"

typedef struct {
    char                prefix[64];
    const vfs_fs_ops_t *ops;
    void               *ctx;
    uint8_t             used;
} vfs_mount_t;

typedef struct {
    uint8_t      used;
    vfs_mount_t *mnt;
    uint64_t     ino;
    uint64_t     offset;
    uint32_t     flags;
} vfs_fd_t;

static vfs_mount_t g_mounts[VFS_MAX_MOUNTS];
static vfs_fd_t    g_fds[VFS_MAX_FDS];

static void v_zero(void *p, uint64_t n) {
    uint8_t *d = (uint8_t *)p;
    for (uint64_t i = 0; i < n; i++) d[i] = 0;
}

static uint32_t v_strlen(const char *s) {
    uint32_t n = 0;
    while (s && s[n]) n++;
    return n;
}

static void v_copy_str(char *dst, const char *src, uint32_t max_len) {
    uint32_t i = 0;
    while (src && src[i] && i + 1 < max_len) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

static int v_starts_with(const char *s, const char *prefix) {
    while (*prefix) {
        if (*s != *prefix) return 0;
        s++; prefix++;
    }
    return 1;
}

void vfs64_init(void) {
    v_zero(g_mounts, sizeof(g_mounts));
    v_zero(g_fds, sizeof(g_fds));
}

int vfs64_mount(const char *mount_point, const vfs_fs_ops_t *ops, void *ctx) {
    if (!mount_point || !ops) return -1;
    for (int i = 0; i < VFS_MAX_MOUNTS; i++) {
        if (!g_mounts[i].used) {
            v_copy_str(g_mounts[i].prefix, mount_point, sizeof(g_mounts[i].prefix));
            g_mounts[i].ops = ops;
            g_mounts[i].ctx = ctx;
            g_mounts[i].used = 1;
            return 0;
        }
    }
    return -2;
}

static vfs_mount_t *resolve_mount(const char *path, const char **out_rel) {
    if (!path || path[0] != '/') return 0;
    vfs_mount_t *best = 0;
    uint32_t best_len = 0;
    for (int i = 0; i < VFS_MAX_MOUNTS; i++) {
        if (!g_mounts[i].used) continue;
        uint32_t plen = v_strlen(g_mounts[i].prefix);
        if (v_starts_with(path, g_mounts[i].prefix)) {
            if (path[plen] == '\0' || path[plen] == '/' || (plen == 1 && g_mounts[i].prefix[0] == '/')) {
                if (plen >= best_len) {
                    best = &g_mounts[i];
                    best_len = plen;
                }
            }
        }
    }
    if (!best) return 0;
    const char *rel = path + best_len;
    while (*rel == '/') rel++;
    if (out_rel) *out_rel = rel;
    return best;
}

int vfs64_open(const char *path, uint32_t flags) {
    const char *rel = 0;
    vfs_mount_t *m = resolve_mount(path, &rel);
    if (!m || !m->ops->open) return -1;
    uint64_t ino = 0;
    if (m->ops->open(m->ctx, rel, flags, &ino) != 0) return -2;

    for (int fd = 3; fd < VFS_MAX_FDS; fd++) {
        if (!g_fds[fd].used) {
            g_fds[fd].used = 1;
            g_fds[fd].mnt = m;
            g_fds[fd].ino = ino;
            g_fds[fd].offset = 0;
            g_fds[fd].flags = flags;
            if ((flags & VFS_O_APPEND) && m->ops->stat) {
                vfs_stat_t st;
                if (m->ops->stat(m->ctx, ino, &st) == 0) g_fds[fd].offset = st.size;
            }
            return fd;
        }
    }
    return -3;
}

int vfs64_close(int fd) {
    if (fd < 0 || fd >= VFS_MAX_FDS || !g_fds[fd].used) return -1;
    g_fds[fd].used = 0;
    g_fds[fd].mnt = 0;
    return 0;
}

int vfs64_read(int fd, void *buf, uint32_t len) {
    if (fd < 0 || fd >= VFS_MAX_FDS || !g_fds[fd].used || !buf) return -1;
    vfs_fd_t *f = &g_fds[fd];
    if (!f->mnt->ops->read) return -2;
    int n = f->mnt->ops->read(f->mnt->ctx, f->ino, f->offset, buf, len);
    if (n > 0) f->offset += (uint64_t)n;
    return n;
}

int vfs64_write(int fd, const void *buf, uint32_t len) {
    if (fd < 0 || fd >= VFS_MAX_FDS || !g_fds[fd].used || !buf) return -1;
    vfs_fd_t *f = &g_fds[fd];
    if (!f->mnt->ops->write) return -2;
    int n = f->mnt->ops->write(f->mnt->ctx, f->ino, f->offset, buf, len);
    if (n > 0) f->offset += (uint64_t)n;
    return n;
}

int64_t vfs64_lseek(int fd, int64_t offset, int whence) {
    if (fd < 0 || fd >= VFS_MAX_FDS || !g_fds[fd].used) return -1;
    vfs_fd_t *f = &g_fds[fd];
    int64_t base = 0;
    if (whence == VFS_SEEK_SET) {
        base = 0;
    } else if (whence == VFS_SEEK_CUR) {
        base = (int64_t)f->offset;
    } else if (whence == VFS_SEEK_END) {
        vfs_stat_t st;
        if (!f->mnt->ops->stat || f->mnt->ops->stat(f->mnt->ctx, f->ino, &st) != 0) return -2;
        base = (int64_t)st.size;
    } else {
        return -3;
    }
    int64_t next = base + offset;
    if (next < 0) return -4;
    f->offset = (uint64_t)next;
    return next;
}

int vfs64_stat(const char *path, vfs_stat_t *out) {
    if (!out) return -1;
    const char *rel = 0;
    vfs_mount_t *m = resolve_mount(path, &rel);
    if (!m || !m->ops->open || !m->ops->stat) return -2;
    uint64_t ino = 0;
    if (m->ops->open(m->ctx, rel, VFS_O_RDONLY, &ino) != 0) return -3;
    return m->ops->stat(m->ctx, ino, out);
}

int vfs64_readdir(const char *dir_path, uint32_t index, vfs_dirent_t *out) {
    if (!out) return -1;
    const char *rel = 0;
    vfs_mount_t *m = resolve_mount(dir_path, &rel);
    if (!m || !m->ops->readdir) return -2;
    uint64_t ino = 0;
    if (rel && rel[0] && m->ops->open) {
        if (m->ops->open(m->ctx, rel, VFS_O_RDONLY, &ino) != 0) return -3;
    }
    return m->ops->readdir(m->ctx, ino, index, out);
}

int vfs64_unlink(const char *path) {
    const char *rel = 0;
    vfs_mount_t *m = resolve_mount(path, &rel);
    if (!m || !m->ops->unlink) return -1;
    return m->ops->unlink(m->ctx, rel);
}

int vfs64_mkdir(const char *path) {
    const char *rel = 0;
    vfs_mount_t *m = resolve_mount(path, &rel);
    if (!m || !m->ops->mkdir) return -1;
    return m->ops->mkdir(m->ctx, rel);
}
