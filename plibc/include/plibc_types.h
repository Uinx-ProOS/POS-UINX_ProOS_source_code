#ifndef _PLIBC_TYPES_H
#define _PLIBC_TYPES_H
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

#define PLIBC_API __attribute__((visibility("default")))
#define PLIBC_VERSION "0.2.0-x64"
#define PLIBC_ABI_VERSION 2

typedef struct {
    uint64_t size;
    uint32_t type;
    uint32_t mode;
} PlibcStat;

#define SYS_PROEL_FORK      1
#define SYS_PROEL_EXIT      2
#define SYS_PROEL_WAIT      3
#define SYS_PROEL_PIPE      4
#define SYS_PROEL_READ      5
#define SYS_PROEL_KILL      6
#define SYS_PROEL_EXEC      7
#define SYS_PROEL_FSTAT     8
#define SYS_PROEL_CHDIR     9
#define SYS_PROEL_DUP       10
#define SYS_PROEL_GETPID    11
#define SYS_PROEL_SBRK      12
#define SYS_PROEL_SLEEP     13
#define SYS_PROEL_UPTIME    14
#define SYS_PROEL_OPEN      15
#define SYS_PROEL_WRITE     16
#define SYS_PROEL_MKNOD     17
#define SYS_PROEL_UNLINK    18
#define SYS_PROEL_LINK      19
#define SYS_PROEL_MKDIR     20
#define SYS_PROEL_CLOSE     21
#define SYS_PROEL_LSEEK     22
#define SYS_PROEL_IOCTL     23
#define SYS_PROEL_MMAP      24
#define SYS_PROEL_PELF_INFO 25
#endif
