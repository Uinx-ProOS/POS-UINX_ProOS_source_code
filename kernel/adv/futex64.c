#include "adv/futex64.h"
#include <string.h>

void futex64_init(futex64_table_t *ft) {
    if (!ft) return;
    memset(ft, 0, sizeof(*ft));
}

int futex64_wait(futex64_table_t *ft, uint64_t uaddr, const uint32_t *word, uint32_t expected, int pid) {
    if (!ft || !word) return -1;
    if (*word != expected) return 1; /* EAGAIN */
    for (int i = 0; i < FUTEX64_MAX_WAITERS; i++) {
        if (!ft->waiters[i].used) {
            ft->waiters[i].used = 1;
            ft->waiters[i].uaddr = uaddr;
            ft->waiters[i].pid = pid;
            return 0;
        }
    }
    return -1;
}

int futex64_wake(futex64_table_t *ft, uint64_t uaddr, int max_wake, int *woken_pids) {
    if (!ft || max_wake <= 0) return 0;
    int n = 0;
    for (int i = 0; i < FUTEX64_MAX_WAITERS && n < max_wake; i++) {
        if (ft->waiters[i].used && ft->waiters[i].uaddr == uaddr) {
            if (woken_pids) woken_pids[n] = ft->waiters[i].pid;
            ft->waiters[i].used = 0;
            n++;
        }
    }
    return n;
}
