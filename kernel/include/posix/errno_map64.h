#ifndef PROOS_POSIX_ERRNO_MAP64_H
#define PROOS_POSIX_ERRNO_MAP64_H
#define P_OK      0
#define P_EPERM   1
#define P_ENOENT  2
#define P_EIO     5
#define P_EBADF   9
#define P_ENOMEM  12
#define P_EACCES  13
#define P_EEXIST  17
#define P_EINVAL  22
#define P_ENOSPC  28
const char *posix_strerror(int err);
#endif
