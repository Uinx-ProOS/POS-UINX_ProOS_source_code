#ifndef PROOS_ADV_RCU64_H
#define PROOS_ADV_RCU64_H

#include <stdint.h>

#define RCU64_MAX_CPUS 16

typedef struct {
    uint64_t gp_seq;
    uint64_t cpu_qs[RCU64_MAX_CPUS];
    int      ncpus;
    int      readers_active[RCU64_MAX_CPUS];
} rcu64_state_t;

void     rcu64_init(rcu64_state_t *r, int ncpus);
void     rcu64_read_lock(rcu64_state_t *r, int cpu);
void     rcu64_read_unlock(rcu64_state_t *r, int cpu);
void     rcu64_quiescent(rcu64_state_t *r, int cpu);
uint64_t rcu64_start_gp(rcu64_state_t *r);
int      rcu64_gp_complete(const rcu64_state_t *r, uint64_t gp);

#endif
