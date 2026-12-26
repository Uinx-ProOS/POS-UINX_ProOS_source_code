#ifndef _PLIBC_SYSCALL_H
#define _PLIBC_SYSCALL_H
#include "plibc_types.h"

PLIBC_API long plibc_syscall(long num, long a1, long a2, long a3, long a4, long a5, long a6);
#endif
