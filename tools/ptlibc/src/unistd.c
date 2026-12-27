#include "../include/unistd.h"
#include "../include/syscall.h"

ssize_t read(int fd, void *buf, size_t len)        { return (ssize_t)proos_syscall3(SYS_READ, fd, (long)buf, (long)len); }
ssize_t write(int fd, const void *buf, size_t len) { return (ssize_t)proos_syscall3(SYS_WRITE, fd, (long)buf, (long)len); }
int open(const char *path, int flags)              { return (int)proos_syscall3(SYS_OPEN, (long)path, flags, 0); }
int close(int fd)                                  { return (int)proos_syscall3(SYS_CLOSE, fd, 0, 0); }
int getpid(void)                                   { return (int)proos_syscall3(SYS_GETPID, 0, 0, 0); }
void _exit(int code) { proos_syscall3(SYS_EXIT, code, 0, 0); for(;;); }
