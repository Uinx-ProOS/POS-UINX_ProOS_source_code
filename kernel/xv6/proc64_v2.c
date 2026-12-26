#include "xv6/proc64_v2.h"
#include <string.h>

void xv6_ptable_init(xv6_ptable_t *pt) {
    memset(pt, 0, sizeof(*pt));
    spinlock64_init(&pt->lock, "ptable");
    pt->next_pid = 1;
    pt->current_pid = -1;
    pt->init_pid = 1;
    for (int i = 0; i < XV6_NPROC; i++) {
        for (int f = 0; f < XV6_NOFILE; f++) pt->procs[i].ofile[f] = -1;
    }
}

static xv6_proc_t *find_locked(xv6_ptable_t *pt, int pid) {
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state != P_UNUSED && pt->procs[i].pid == pid) {
            return &pt->procs[i];
        }
    }
    return 0;
}

xv6_proc_t *xv6_find_proc(xv6_ptable_t *pt, int pid) {
    if (!pt) return 0;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *p = find_locked(pt, pid);
    spinlock64_release(&pt->lock);
    return p;
}

xv6_proc_t *xv6_allocproc(xv6_ptable_t *pt, const char *name) {
    if (!pt) return 0;
    spinlock64_acquire(&pt->lock);
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == P_UNUSED) {
            xv6_proc_t *p = &pt->procs[i];
            memset(p, 0, sizeof(*p));
            p->state = P_EMBRYO;
            p->pid = pt->next_pid++;
            p->ppid = 0;
            for (int f = 0; f < XV6_NOFILE; f++) p->ofile[f] = -1;
            strncpy(p->name, name ? name : "proc", sizeof(p->name) - 1);
            strncpy(p->cwd, "/", sizeof(p->cwd) - 1);
            spinlock64_release(&pt->lock);
            return p;
        }
    }
    spinlock64_release(&pt->lock);
    return 0;
}

int xv6_fork(xv6_ptable_t *pt, int parent_pid) {
    if (!pt) return -1;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *par = find_locked(pt, parent_pid);
    if (!par) {
        spinlock64_release(&pt->lock);
        return -1;
    }
    xv6_proc_t *np = 0;
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == P_UNUSED) { np = &pt->procs[i]; break; }
    }
    if (!np) {
        spinlock64_release(&pt->lock);
        return -2;
    }
    *np = *par;
    np->pid = pt->next_pid++;
    np->ppid = par->pid;
    np->state = P_RUNNABLE;
    np->killed = 0;
    np->exit_status = 0;
    np->chan = 0;
    np->ticks_used = 0;
    int child_pid = np->pid;
    spinlock64_release(&pt->lock);
    return child_pid;
}

static void wakeup_locked(xv6_ptable_t *pt, const void *chan) {
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == P_SLEEPING && pt->procs[i].chan == chan) {
            pt->procs[i].state = P_RUNNABLE;
            pt->procs[i].chan = 0;
        }
    }
}

int xv6_exit(xv6_ptable_t *pt, int pid, int status) {
    if (!pt) return -1;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *p = find_locked(pt, pid);
    if (!p) {
        spinlock64_release(&pt->lock);
        return -1;
    }
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state != P_UNUSED && pt->procs[i].ppid == pid) {
            pt->procs[i].ppid = pt->init_pid;
            if (pt->procs[i].state == P_ZOMBIE) {
                wakeup_locked(pt, find_locked(pt, pt->init_pid));
            }
        }
    }
    p->exit_status = status;
    p->state = P_ZOMBIE;
    xv6_proc_t *par = find_locked(pt, p->ppid);
    if (par) wakeup_locked(pt, par);
    spinlock64_release(&pt->lock);
    return 0;
}

int xv6_wait(xv6_ptable_t *pt, int parent_pid, int *out_status) {
    if (!pt) return -1;
    spinlock64_acquire(&pt->lock);
    int havekids = 0;
    for (int i = 0; i < XV6_NPROC; i++) {
        xv6_proc_t *p = &pt->procs[i];
        if (p->state == P_UNUSED || p->ppid != parent_pid) continue;
        havekids = 1;
        if (p->state == P_ZOMBIE) {
            int zpid = p->pid;
            if (out_status) *out_status = p->exit_status;
            p->state = P_UNUSED;
            p->pid = 0;
            p->ppid = 0;
            spinlock64_release(&pt->lock);
            return zpid;
        }
    }
    spinlock64_release(&pt->lock);
    return havekids ? 0 : -1;
}

int xv6_kill(xv6_ptable_t *pt, int pid) {
    if (!pt) return -1;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *p = find_locked(pt, pid);
    if (!p) {
        spinlock64_release(&pt->lock);
        return -1;
    }
    p->killed = 1;
    if (p->state == P_SLEEPING) {
        p->state = P_RUNNABLE;
        p->chan = 0;
    }
    spinlock64_release(&pt->lock);
    return 0;
}

void xv6_sleep(xv6_ptable_t *pt, int pid, const void *chan) {
    if (!pt || !chan) return;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *p = find_locked(pt, pid);
    if (p) {
        p->chan = chan;
        p->state = P_SLEEPING;
    }
    spinlock64_release(&pt->lock);
}

int xv6_wakeup(xv6_ptable_t *pt, const void *chan) {
    if (!pt || !chan) return 0;
    int woken = 0;
    spinlock64_acquire(&pt->lock);
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == P_SLEEPING && pt->procs[i].chan == chan) {
            pt->procs[i].state = P_RUNNABLE;
            pt->procs[i].chan = 0;
            woken++;
        }
    }
    spinlock64_release(&pt->lock);
    return woken;
}

int xv6_yield(xv6_ptable_t *pt, int pid) {
    if (!pt) return -1;
    spinlock64_acquire(&pt->lock);
    xv6_proc_t *p = find_locked(pt, pid);
    if (!p) { spinlock64_release(&pt->lock); return -1; }
    p->state = P_RUNNABLE;
    spinlock64_release(&pt->lock);
    return 0;
}

xv6_proc_t *xv6_schedule_next(xv6_ptable_t *pt) {
    if (!pt) return 0;
    spinlock64_acquire(&pt->lock);
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == P_RUNNABLE) {
            pt->procs[i].state = P_RUNNING;
            pt->procs[i].ticks_used++;
            pt->current_pid = pt->procs[i].pid;
            spinlock64_release(&pt->lock);
            return &pt->procs[i];
        }
    }
    spinlock64_release(&pt->lock);
    return 0;
}

int xv6_count_state(const xv6_ptable_t *pt, xv6_procstate_t st) {
    int n = 0;
    for (int i = 0; i < XV6_NPROC; i++) {
        if (pt->procs[i].state == st) n++;
    }
    return n;
}
