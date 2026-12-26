#ifndef PROOS_CORE_TIMER64_H
#define PROOS_CORE_TIMER64_H

#include <stdint.h>

#define TIMER64_MAX_EVENTS 32

typedef void (*timer64_cb_t)(uint64_t id, void *ctx);

typedef struct {
    int          active;
    uint64_t     id;
    uint64_t     expires;
    uint64_t     period;
    timer64_cb_t cb;
    void        *ctx;
} timer64_event_t;

typedef struct {
    uint64_t        ticks;
    uint32_t        hz;
    uint64_t        next_id;
    timer64_event_t events[TIMER64_MAX_EVENTS];
} timer64_t;

void     timer64_init(timer64_t *t, uint32_t hz);
uint64_t timer64_add(timer64_t *t, uint64_t delay_ticks, uint64_t period_ticks, timer64_cb_t cb, void *ctx);
int      timer64_cancel(timer64_t *t, uint64_t id);
int      timer64_tick(timer64_t *t, uint64_t n_ticks);
uint64_t timer64_uptime_ms(const timer64_t *t);

#endif
