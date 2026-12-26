#ifndef PROOS_ADV_CGROUP64_H
#define PROOS_ADV_CGROUP64_H

#include <stdint.h>

typedef struct {
    char     name[24];
    uint64_t mem_limit;
    uint64_t mem_used;
    uint32_t pid_limit;
    uint32_t pid_used;
    uint32_t cpu_shares;
    uint64_t cpu_ticks;
    uint64_t oom_hits;
} cgroup64_t;

void cgroup64_init(cgroup64_t *cg, const char *name, uint64_t mem_limit, uint32_t pid_limit, uint32_t cpu_shares);
int  cgroup64_charge_mem(cgroup64_t *cg, uint64_t bytes);
void cgroup64_uncharge_mem(cgroup64_t *cg, uint64_t bytes);
int  cgroup64_add_pid(cgroup64_t *cg);
void cgroup64_del_pid(cgroup64_t *cg);
void cgroup64_account_cpu(cgroup64_t *cg, uint64_t ticks);

#endif
