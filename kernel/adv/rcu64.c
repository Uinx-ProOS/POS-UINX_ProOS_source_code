#include "adv/rcu64.h"
#include <string.h>

void rcu64_init(rcu64_state_t *r, int ncpus) {
    if (!r) return;
    memset(r, 0, sizeof(*r));
    if (ncpus < 1) ncpus = 1;
    if (ncpus > RCU64_MAX_CPUS) ncpus = RCU64_MAX_CPUS;
    r->ncpus = ncpus;
}

void rcu64_read_lock(rcu64_state_t *r, int cpu) {
    if (r && cpu >= 0 && cpu < r->ncpus) r->readers_active[cpu]++;
}

void rcu64_read_unlock(rcu64_state_t *r, int cpu) {
    if (r && cpu >= 0 && cpu < r->ncpus && r->readers_active[cpu] > 0) {
        r->readers_active[cpu]--;
        if (r->readers_active[cpu] == 0) r->cpu_qs[cpu] = r->gp_seq;
    }
}

void rcu64_quiescent(rcu64_state_t *r, int cpu) {
    if (r && cpu >= 0 && cpu < r->ncpus && r->readers_active[cpu] == 0) {
        r->cpu_qs[cpu] = r->gp_seq;
    }
}

uint64_t rcu64_start_gp(rcu64_state_t *r) {
    if (!r) return 0;
    return ++r->gp_seq;
}

int rcu64_gp_complete(const rcu64_state_t *r, uint64_t gp) {
    if (!r) return 0;
    for (int i = 0; i < r->ncpus; i++) {
        if (r->cpu_qs[i] < gp) return 0;
    }
    return 1;
}
