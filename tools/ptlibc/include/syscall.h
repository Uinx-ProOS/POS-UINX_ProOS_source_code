#ifndef _PTLIBC_SYSCALL_H
#define _PTLIBC_SYSCALL_H
#include "stdint.h"

#define SYS_READ   0
#define SYS_WRITE  1
#define SYS_OPEN   2
#define SYS_CLOSE  3
#define SYS_GETPID 39
#define SYS_EXIT   60

static inline long proos_syscall3(long num, long a1, long a2, long a3) {
    long ret = -1;
#if defined(__x86_64__)
    __asm__ volatile("syscall"
                     : "=a"(ret)
                     : "a"(num), "D"(a1), "S"(a2), "d"(a3)
                     : "rcx", "r11", "memory");
#elif defined(__i386__)
    __asm__ volatile("int $0x80"
                     : "=a"(ret)
                     : "a"(num), "b"(a1), "c"(a2), "d"(a3)
                     : "memory");
#else
    (void)num; (void)a1; (void)a2; (void)a3;
#endif
    return ret;
}

#endif
