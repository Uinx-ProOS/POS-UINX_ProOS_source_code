#ifndef _PLIBC_H
#define _PLIBC_H
#include "plibc_types.h"
#include "plibc_syscall.h"

PLIBC_API const char *plibc_version(void);
PLIBC_API int         plibc_abi_check(int expected);

PLIBC_API int     plibc_open(const char *path, int flags, int mode);
PLIBC_API ssize_t plibc_read(int fd, void *buf, size_t n);
PLIBC_API ssize_t plibc_write(int fd, const void *buf, size_t n);
PLIBC_API int     plibc_close(int fd);
PLIBC_API int     plibc_fstat(int fd, PlibcStat *st);

PLIBC_API int   plibc_getpid(void);
PLIBC_API int   plibc_pipe(int fds[2]);
PLIBC_API pid_t plibc_fork(void);
PLIBC_API int   plibc_waitpid(pid_t pid, int *status);

PLIBC_API void *plibc_mmap_anon(size_t len);
PLIBC_API int   plibc_munmap(void *addr, size_t len);
#endif
