#include "adv/cgroup64.h"
#include <string.h>

void cgroup64_init(cgroup64_t *cg, const char *name, uint64_t mem_limit, uint32_t pid_limit, uint32_t cpu_shares) {
    if (!cg) return;
    memset(cg, 0, sizeof(*cg));
    if (name) {
        size_t n = strlen(name);
        if (n >= sizeof(cg->name)) n = sizeof(cg->name) - 1u;
        memcpy(cg->name, name, n);
        cg->name[n] = '\0';
    }
    cg->mem_limit = mem_limit;
    cg->pid_limit = pid_limit;
    cg->cpu_shares = cpu_shares ? cpu_shares : 1024u;
}

int cgroup64_charge_mem(cgroup64_t *cg, uint64_t bytes) {
    if (!cg) return -1;
    if (cg->mem_limit > 0 && cg->mem_used + bytes > cg->mem_limit) {
        cg->oom_hits++;
        return -1;
    }
    cg->mem_used += bytes;
    return 0;
}

void cgroup64_uncharge_mem(cgroup64_t *cg, uint64_t bytes) {
    if (!cg) return;
    if (bytes >= cg->mem_used) cg->mem_used = 0;
    else cg->mem_used -= bytes;
}

int cgroup64_add_pid(cgroup64_t *cg) {
    if (!cg) return -1;
    if (cg->pid_limit > 0 && cg->pid_used >= cg->pid_limit) return -1;
    cg->pid_used++;
    return 0;
}

void cgroup64_del_pid(cgroup64_t *cg) {
    if (!cg || cg->pid_used == 0) return;
    cg->pid_used--;
}

void cgroup64_account_cpu(cgroup64_t *cg, uint64_t ticks) {
    if (cg) cg->cpu_ticks += ticks;
}
