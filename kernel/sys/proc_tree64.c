#include "sys/proc_tree64.h"
#include <string.h>

void ptree64_init(ptree64_t *pt) {
    if (!pt) return;
    memset(pt, 0, sizeof(*pt));
}

int ptree64_add(ptree64_t *pt, int pid, int ppid, int pgid, int sid) {
    if (!pt || pid <= 0) return -1;
    for (int i = 0; i < PTREE64_MAX; i++) {
        if (!pt->nodes[i].in_use) {
            pt->nodes[i].in_use = 1;
            pt->nodes[i].pid = pid;
            pt->nodes[i].ppid = ppid;
            pt->nodes[i].pgid = pgid;
            pt->nodes[i].sid = sid;
            return 0;
        }
    }
    return -1;
}

int ptree64_setpgid(ptree64_t *pt, int pid, int pgid) {
    if (!pt) return -1;
    for (int i = 0; i < PTREE64_MAX; i++) {
        if (pt->nodes[i].in_use && pt->nodes[i].pid == pid) {
            pt->nodes[i].pgid = pgid;
            return 0;
        }
    }
    return -1;
}

int ptree64_setsid(ptree64_t *pt, int pid) {
    if (!pt) return -1;
    for (int i = 0; i < PTREE64_MAX; i++) {
        if (pt->nodes[i].in_use && pt->nodes[i].pid == pid) {
            if (pt->nodes[i].pgid == pid) return -1; /* already leader */
            pt->nodes[i].sid = pid;
            pt->nodes[i].pgid = pid;
            return pid;
        }
    }
    return -1;
}

int ptree64_count_pgrp(const ptree64_t *pt, int pgid) {
    if (!pt) return 0;
    int c = 0;
    for (int i = 0; i < PTREE64_MAX; i++) {
        if (pt->nodes[i].in_use && pt->nodes[i].pgid == pgid) c++;
    }
    return c;
}

int ptree64_reparent_children(ptree64_t *pt, int dead_pid, int new_ppid) {
    if (!pt) return 0;
    int moved = 0;
    for (int i = 0; i < PTREE64_MAX; i++) {
        if (pt->nodes[i].in_use && pt->nodes[i].ppid == dead_pid) {
            pt->nodes[i].ppid = new_ppid;
            moved++;
        }
    }
    return moved;
}
