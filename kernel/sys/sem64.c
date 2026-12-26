#include "sys/sem64.h"
#include <string.h>

void sem64_init(sem64_t *s, int initial) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
    s->value = initial;
}

int sem64_wait(sem64_t *s, int pid) {
    if (!s) return -1;
    if (s->value > 0) {
        s->value--;
        return 1; /* acquired */
    }
    if (s->wcount >= SEM64_MAX_WAITERS) return -1;
    s->waiters[s->wtail] = pid;
    s->wtail = (s->wtail + 1) % SEM64_MAX_WAITERS;
    s->wcount++;
    return 0; /* queued */
}

int sem64_post(sem64_t *s, int *woken_pid) {
    if (!s) return -1;
    if (s->wcount > 0) {
        int pid = s->waiters[s->whead];
        s->whead = (s->whead + 1) % SEM64_MAX_WAITERS;
        s->wcount--;
        if (woken_pid) *woken_pid = pid;
        return 1;
    }
    s->value++;
    if (woken_pid) *woken_pid = -1;
    return 0;
}

void rwlock64_init(rwlock64_t *rw) {
    if (!rw) return;
    rw->readers = 0;
    rw->writer = 0;
}

int rwlock64_try_rlock(rwlock64_t *rw) {
    if (!rw || rw->writer) return -1;
    rw->readers++;
    return 0;
}

int rwlock64_runlock(rwlock64_t *rw) {
    if (!rw || rw->readers <= 0) return -1;
    rw->readers--;
    return 0;
}

int rwlock64_try_wlock(rwlock64_t *rw) {
    if (!rw || rw->writer || rw->readers > 0) return -1;
    rw->writer = 1;
    return 0;
}

int rwlock64_wunlock(rwlock64_t *rw) {
    if (!rw || !rw->writer) return -1;
    rw->writer = 0;
    return 0;
}
