#ifndef _PROEL_SYSCALL_H
#define _PROEL_SYSCALL_H
#include <stdint.h>

#define PROEL_SYS_FORK      1
#define PROEL_SYS_EXIT      2
#define PROEL_SYS_WAIT      3
#define PROEL_SYS_PIPE      4
#define PROEL_SYS_READ      5
#define PROEL_SYS_KILL      6
#define PROEL_SYS_EXEC      7
#define PROEL_SYS_FSTAT     8
#define PROEL_SYS_CHDIR     9
#define PROEL_SYS_DUP       10
#define PROEL_SYS_GETPID    11
#define PROEL_SYS_SBRK      12
#define PROEL_SYS_SLEEP     13
#define PROEL_SYS_UPTIME    14
#define PROEL_SYS_OPEN      15
#define PROEL_SYS_WRITE     16
#define PROEL_SYS_MKNOD     17
#define PROEL_SYS_UNLINK    18
#define PROEL_SYS_LINK      19
#define PROEL_SYS_MKDIR     20
#define PROEL_SYS_CLOSE     21
#define PROEL_SYS_LSEEK     22
#define PROEL_SYS_IOCTL     23
#define PROEL_SYS_MMAP      24
#define PROEL_SYS_PELF_INFO 25

long proel_syscall_dispatch(uint32_t num, uintptr_t a1, uintptr_t a2, uintptr_t a3);
#endif
