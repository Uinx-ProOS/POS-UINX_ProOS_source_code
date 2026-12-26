#include "../include/plibc.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int plibc_open(const char *path, int flags, int mode) {
#ifdef PROEL_KERNEL_X64
    return (int)plibc_syscall(SYS_PROEL_OPEN, (long)path, flags, mode, 0, 0, 0);
#else
    return open(path, flags, (mode_t)mode);
#endif
}
ssize_t plibc_read(int fd, void *buf, size_t n) {
#ifdef PROEL_KERNEL_X64
    return (ssize_t)plibc_syscall(SYS_PROEL_READ, fd, (long)buf, (long)n, 0, 0, 0);
#else
    return read(fd, buf, n);
#endif
}
ssize_t plibc_write(int fd, const void *buf, size_t n) {
#ifdef PROEL_KERNEL_X64
    return (ssize_t)plibc_syscall(SYS_PROEL_WRITE, fd, (long)buf, (long)n, 0, 0, 0);
#else
    return write(fd, buf, n);
#endif
}
int plibc_close(int fd) {
#ifdef PROEL_KERNEL_X64
    return (int)plibc_syscall(SYS_PROEL_CLOSE, fd, 0, 0, 0, 0, 0);
#else
    return close(fd);
#endif
}
int plibc_fstat(int fd, PlibcStat *st) {
    if (!st) return -1;
    struct stat hs;
    if (fstat(fd, &hs) != 0) return -1;
    st->size = (uint64_t)hs.st_size;
    st->mode = (uint32_t)hs.st_mode;
    st->type = S_ISDIR(hs.st_mode) ? 1u : (S_ISREG(hs.st_mode) ? 2u : 0u);
    return 0;
}
