#ifndef _PTLIBC_PERRNO_H
#define _PTLIBC_PERRNO_H

#define P_EPERM    1
#define P_ENOENT   2
#define P_ESRCH    3
#define P_EINTR    4
#define P_EIO      5
#define P_EBADF    9
#define P_ECHILD   10
#define P_EAGAIN   11
#define P_ENOMEM   12
#define P_EACCES   13
#define P_EEXIST   17
#define P_ENOTDIR  20
#define P_EISDIR   21
#define P_EINVAL   22
#define P_EMFILE   24
#define P_EPIPE    32

const char *p_strerror(int errnum);

#endif
