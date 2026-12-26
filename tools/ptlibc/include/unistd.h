#ifndef _PTLIBC_UNISTD_H
#define _PTLIBC_UNISTD_H
#include "stdint.h"
ssize_t read(int fd, void *buf, size_t len);
ssize_t write(int fd, const void *buf, size_t len);
int open(const char *path, int flags);
int close(int fd);
int getpid(void);
void _exit(int code);
#endif
