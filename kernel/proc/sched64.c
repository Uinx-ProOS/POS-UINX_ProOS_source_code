/*
 * sched64.c - 64-bit process table with fork/exec/waitpid
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../include/proc64.h"
#include "../include/kernel64.h"

static Proc64 procs[PROEL_MAX_PROCS];
static int next_pid = 1;
static int cur_idx = 0;

static void copy_name(char dst[PROEL_NAME_LEN], const char *src) {
    int i = 0;
    while (i + 1 < PROEL_NAME_LEN && src && src[i]) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

void sched64_init(void) {
    for (int i = 0; i < PROEL_MAX_PROCS; i++) {
        procs[i].state = PROC_UNUSED;
        procs[i].pid = 0;
        procs[i].ppid = 0;
        procs[i].exit_code = 0;
    }
    procs[0].pid = 1;
    procs[0].ppid = 0;
    procs[0].state = PROC_RUNNING;
    copy_name(procs[0].name, "prinit");
    next_pid = 2;
    cur_idx = 0;
}

Proc64 *sched64_create(const char *name, uint64_t entry, int ppid) {
    for (int i = 0; i < PROEL_MAX_PROCS; i++) {
        if (procs[i].state == PROC_UNUSED) {
            procs[i].pid = next_pid++;
            procs[i].ppid = ppid;
            procs[i].state = PROC_RUNNABLE;
            procs[i].exit_code = 0;
            procs[i].ctx.rip = entry;
            procs[i].ctx.rflags = 0x202ULL;
            copy_name(procs[i].name, name);
            return &procs[i];
        }
    }
    return (Proc64 *)0;
}

Proc64 *sched64_current(void) { return &procs[cur_idx]; }
int sched64_getpid(void) { return procs[cur_idx].pid; }

int sched64_fork(void) {
    Proc64 *parent = &procs[cur_idx];
    Proc64 *child = sched64_create(parent->name, parent->ctx.rip, parent->pid);
    if (!child) return -1;
    child->cr3 = parent->cr3;
    child->ustack_top = parent->ustack_top;
    child->heap_brk = parent->heap_brk;
    child->ctx = parent->ctx;
    return child->pid;
}

int sched64_exec(const char *name, uint64_t new_entry) {
    Proc64 *p = &procs[cur_idx];
    copy_name(p->name, name);
    p->ctx.rip = new_entry;
    p->state = PROC_RUNNING;
    return 0;
}

int sched64_waitpid(int pid, int *status) {
    for (int i = 0; i < PROEL_MAX_PROCS; i++) {
        if (procs[i].state == PROC_ZOMBIE &&
            (pid <= 0 || procs[i].pid == pid)) {
            int ret = procs[i].pid;
            if (status) *status = procs[i].exit_code;
            procs[i].state = PROC_UNUSED;
            return ret;
        }
    }
    return -1;
}

void sched64_yield(void) {
    int start = cur_idx;
    for (int k = 1; k < PROEL_MAX_PROCS; k++) {
        int idx = (start + k) % PROEL_MAX_PROCS;
        if (procs[idx].state == PROC_RUNNABLE) {
            if (procs[cur_idx].state == PROC_RUNNING) procs[cur_idx].state = PROC_RUNNABLE;
            cur_idx = idx;
            procs[cur_idx].state = PROC_RUNNING;
            return;
        }
    }
}

int sched64_exit(int code) {
    procs[cur_idx].exit_code = code;
    procs[cur_idx].state = PROC_ZOMBIE;
    sched64_yield();
    return code;
}

int sched64_kill(int pid) {
    for (int i = 0; i < PROEL_MAX_PROCS; i++) {
        if (procs[i].state != PROC_UNUSED && procs[i].pid == pid) {
            procs[i].state = PROC_ZOMBIE;
            procs[i].exit_code = -9;
            return 0;
        }
    }
    return -1;
}
