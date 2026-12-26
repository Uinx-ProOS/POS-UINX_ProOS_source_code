#include "xv6/spinlock64.h"

void spinlock64_init(spinlock64_t *lk, const char *name) {
    lk->locked = 0;
    lk->name = name ? name : "spin";
    lk->cpu_id = -1;
    lk->acquires = 0;
    lk->contentions = 0;
}

void spinlock64_acquire(spinlock64_t *lk) {
    while (__sync_lock_test_and_set(&lk->locked, 1u) != 0u) {
        lk->contentions++;
    }
    __sync_synchronize();
    lk->cpu_id = 0;
    lk->acquires++;
}

void spinlock64_release(spinlock64_t *lk) {
    lk->cpu_id = -1;
    __sync_synchronize();
    __sync_lock_release(&lk->locked);
}

int spinlock64_holding(const spinlock64_t *lk) {
    return lk && lk->locked != 0u;
}

void sleeplock64_init(sleeplock64_t *lk, const char *name) {
    spinlock64_init(&lk->lk, name);
    lk->locked = 0;
    lk->name = name ? name : "sleep";
    lk->pid = -1;
}

void sleeplock64_acquire(sleeplock64_t *lk, int pid) {
    spinlock64_acquire(&lk->lk);
    while (lk->locked) {
        spinlock64_release(&lk->lk);
        spinlock64_acquire(&lk->lk);
    }
    lk->locked = 1;
    lk->pid = pid;
    spinlock64_release(&lk->lk);
}

void sleeplock64_release(sleeplock64_t *lk, int pid) {
    (void)pid;
    spinlock64_acquire(&lk->lk);
    lk->locked = 0;
    lk->pid = -1;
    spinlock64_release(&lk->lk);
}

int sleeplock64_holding(sleeplock64_t *lk, int pid) {
    int r;
    spinlock64_acquire(&lk->lk);
    r = (lk->locked && lk->pid == pid);
    spinlock64_release(&lk->lk);
    return r;
}
