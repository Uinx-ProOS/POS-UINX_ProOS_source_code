#include "../include/proel_syscall.h"
#include <stdio.h>
#include <string.h>

static long g_pid = 1;
static long g_uptime = 1;

long proel_syscall_dispatch(uint32_t num, uintptr_t a1, uintptr_t a2, uintptr_t a3) {
    switch (num) {
        case PROEL_SYS_GETPID:
            return g_pid;
        case PROEL_SYS_UPTIME:
            return g_uptime;
        case PROEL_SYS_WRITE: {
            if (a1 == 1 || a1 == 2) {
                const char *s = (const char *)a2;
                if (!s) return -14;
                fwrite(s, 1, (size_t)a3, a1 == 1 ? stdout : stderr);
                return (long)a3;
            }
            return -9;
        }
        default:
            return -38; /* ENOSYS */
    }
}
