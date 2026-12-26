#ifndef PROOS_SYS_SEM64_H
#define PROOS_SYS_SEM64_H

#include <stdint.h>

#define SEM64_MAX_WAITERS 16

typedef struct {
    int      value;
    int      waiters[SEM64_MAX_WAITERS];
    int      whead;
    int      wtail;
    int      wcount;
} sem64_t;

typedef struct {
    int readers;
    int writer;
} rwlock64_t;

void sem64_init(sem64_t *s, int initial);
int  sem64_wait(sem64_t *s, int pid);
int  sem64_post(sem64_t *s, int *woken_pid);

void rwlock64_init(rwlock64_t *rw);
int  rwlock64_try_rlock(rwlock64_t *rw);
int  rwlock64_runlock(rwlock64_t *rw);
int  rwlock64_try_wlock(rwlock64_t *rw);
int  rwlock64_wunlock(rwlock64_t *rw);

#endif
