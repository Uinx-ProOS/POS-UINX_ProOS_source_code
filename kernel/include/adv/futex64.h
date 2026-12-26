#ifndef PROOS_ADV_FUTEX64_H
#define PROOS_ADV_FUTEX64_H

#include <stdint.h>

#define FUTEX64_MAX_WAITERS 32

typedef struct {
    int      used;
    uint64_t uaddr;
    int      pid;
} futex64_waiter_t;

typedef struct {
    futex64_waiter_t waiters[FUTEX64_MAX_WAITERS];
} futex64_table_t;

void futex64_init(futex64_table_t *ft);
int  futex64_wait(futex64_table_t *ft, uint64_t uaddr, const uint32_t *word, uint32_t expected, int pid);
int  futex64_wake(futex64_table_t *ft, uint64_t uaddr, int max_wake, int *woken_pids);

#endif
