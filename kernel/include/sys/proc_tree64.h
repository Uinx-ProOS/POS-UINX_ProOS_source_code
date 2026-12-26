#ifndef PROOS_SYS_PROC_TREE64_H
#define PROOS_SYS_PROC_TREE64_H

#include <stdint.h>

#define PTREE64_MAX 32

typedef struct {
    int in_use;
    int pid;
    int ppid;
    int pgid;
    int sid;
    int fg;
} ptree64_node_t;

typedef struct {
    ptree64_node_t nodes[PTREE64_MAX];
} ptree64_t;

void ptree64_init(ptree64_t *pt);
int  ptree64_add(ptree64_t *pt, int pid, int ppid, int pgid, int sid);
int  ptree64_setpgid(ptree64_t *pt, int pid, int pgid);
int  ptree64_setsid(ptree64_t *pt, int pid);
int  ptree64_count_pgrp(const ptree64_t *pt, int pgid);
int  ptree64_reparent_children(ptree64_t *pt, int dead_pid, int new_ppid);

#endif
