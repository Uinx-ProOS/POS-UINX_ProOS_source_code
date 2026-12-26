#ifndef PROOS_XV6_PROC64_V2_H
#define PROOS_XV6_PROC64_V2_H

#include <stdint.h>
#include "xv6/spinlock64.h"

#define XV6_NPROC 64
#define XV6_NOFILE 16

typedef enum {
    P_UNUSED = 0,
    P_EMBRYO,
    P_SLEEPING,
    P_RUNNABLE,
    P_RUNNING,
    P_ZOMBIE
} xv6_procstate_t;

typedef struct xv6_proc {
    int              pid;
    int              ppid;
    xv6_procstate_t  state;
    const void      *chan;
    int              killed;
    int              exit_status;
    uint64_t         sz;
    uint64_t         ticks_used;
    char             name[16];
    char             cwd[64];
    int              ofile[XV6_NOFILE];
} xv6_proc_t;

typedef struct {
    spinlock64_t lock;
    xv6_proc_t   procs[XV6_NPROC];
    int          next_pid;
    int          current_pid;
    int          init_pid;
} xv6_ptable_t;

void        xv6_ptable_init(xv6_ptable_t *pt);
xv6_proc_t *xv6_allocproc(xv6_ptable_t *pt, const char *name);
xv6_proc_t *xv6_find_proc(xv6_ptable_t *pt, int pid);
int         xv6_fork(xv6_ptable_t *pt, int parent_pid);
int         xv6_exit(xv6_ptable_t *pt, int pid, int status);
int         xv6_wait(xv6_ptable_t *pt, int parent_pid, int *out_status);
int         xv6_kill(xv6_ptable_t *pt, int pid);
void        xv6_sleep(xv6_ptable_t *pt, int pid, const void *chan);
int         xv6_wakeup(xv6_ptable_t *pt, const void *chan);
int         xv6_yield(xv6_ptable_t *pt, int pid);
xv6_proc_t *xv6_schedule_next(xv6_ptable_t *pt);
int         xv6_count_state(const xv6_ptable_t *pt, xv6_procstate_t st);

#endif
