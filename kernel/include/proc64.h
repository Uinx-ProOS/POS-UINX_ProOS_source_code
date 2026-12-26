#ifndef _PROEL_PROC64_H
#define _PROEL_PROC64_H
#include <stdint.h>

#define PROEL_MAX_PROCS 64
#define PROEL_MAX_FDS   16
#define PROEL_NAME_LEN  32

typedef enum {
    PROC_UNUSED = 0,
    PROC_EMBRYO,
    PROC_RUNNABLE,
    PROC_RUNNING,
    PROC_SLEEPING,
    PROC_ZOMBIE
} ProcState64;

typedef struct {
    uint64_t r15, r14, r13, r12, rbp, rbx;
    uint64_t rip;
    uint64_t rsp;
    uint64_t rflags;
} Context64;

typedef struct {
    int         pid;
    int         ppid;
    ProcState64 state;
    int         exit_code;
    char        name[PROEL_NAME_LEN];
    uint64_t    cr3;
    uint64_t    kstack_top;
    uint64_t    ustack_top;
    uint64_t    heap_brk;
    uint64_t    wake_tick;
    Context64   ctx;
} Proc64;

void    sched64_init(void);
Proc64 *sched64_create(const char *name, uint64_t entry, int ppid);
Proc64 *sched64_current(void);
int     sched64_getpid(void);
int     sched64_fork(void);
int     sched64_exec(const char *name, uint64_t new_entry);
int     sched64_waitpid(int pid, int *status);
void    sched64_yield(void);
int     sched64_exit(int code);
int     sched64_kill(int pid);

#endif
