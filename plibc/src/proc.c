#include "../include/plibc.h"
#include <unistd.h>
#include <sys/wait.h>

int plibc_getpid(void) {
#ifdef PROEL_KERNEL_X64
    return (int)plibc_syscall(SYS_PROEL_GETPID, 0, 0, 0, 0, 0, 0);
#else
    return (int)getpid();
#endif
}
int plibc_pipe(int fds[2]) { return pipe(fds); }
pid_t plibc_fork(void) { return fork(); }
int plibc_waitpid(pid_t pid, int *status) { return (int)waitpid(pid, status, 0); }
