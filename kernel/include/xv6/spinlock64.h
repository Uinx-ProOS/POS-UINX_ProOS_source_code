#ifndef PROOS_XV6_SPINLOCK64_H
#define PROOS_XV6_SPINLOCK64_H

#include <stdint.h>

typedef struct {
    volatile uint32_t locked;
    const char       *name;
    int               cpu_id;
    uint64_t          acquires;
    uint64_t          contentions;
} spinlock64_t;

typedef struct {
    uint32_t     locked;
    spinlock64_t lk;
    const char  *name;
    int          pid;
} sleeplock64_t;

void spinlock64_init(spinlock64_t *lk, const char *name);
void spinlock64_acquire(spinlock64_t *lk);
void spinlock64_release(spinlock64_t *lk);
int  spinlock64_holding(const spinlock64_t *lk);

void sleeplock64_init(sleeplock64_t *lk, const char *name);
void sleeplock64_acquire(sleeplock64_t *lk, int pid);
void sleeplock64_release(sleeplock64_t *lk, int pid);
int  sleeplock64_holding(sleeplock64_t *lk, int pid);

#endif
