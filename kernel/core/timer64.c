#include "core/timer64.h"
#include <string.h>

void timer64_init(timer64_t *t, uint32_t hz) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
    t->hz = hz ? hz : 100u;
    t->next_id = 1;
}

uint64_t timer64_add(timer64_t *t, uint64_t delay_ticks, uint64_t period_ticks, timer64_cb_t cb, void *ctx) {
    if (!t || !cb) return 0;
    for (int i = 0; i < TIMER64_MAX_EVENTS; i++) {
        if (!t->events[i].active) {
            t->events[i].active = 1;
            t->events[i].id = t->next_id++;
            t->events[i].expires = t->ticks + delay_ticks;
            t->events[i].period = period_ticks;
            t->events[i].cb = cb;
            t->events[i].ctx = ctx;
            return t->events[i].id;
        }
    }
    return 0;
}

int timer64_cancel(timer64_t *t, uint64_t id) {
    if (!t || id == 0) return -1;
    for (int i = 0; i < TIMER64_MAX_EVENTS; i++) {
        if (t->events[i].active && t->events[i].id == id) {
            t->events[i].active = 0;
            return 0;
        }
    }
    return -1;
}

int timer64_tick(timer64_t *t, uint64_t n_ticks) {
    if (!t) return 0;
    int fired = 0;
    for (uint64_t k = 0; k < n_ticks; k++) {
        t->ticks++;
        for (int i = 0; i < TIMER64_MAX_EVENTS; i++) {
            timer64_event_t *ev = &t->events[i];
            if (ev->active && t->ticks >= ev->expires) {
                timer64_cb_t cb = ev->cb;
                uint64_t id = ev->id;
                void *ctx = ev->ctx;
                if (ev->period > 0) ev->expires = t->ticks + ev->period;
                else ev->active = 0;
                cb(id, ctx);
                fired++;
            }
        }
    }
    return fired;
}

uint64_t timer64_uptime_ms(const timer64_t *t) {
    if (!t || t->hz == 0) return 0;
    return (t->ticks * 1000ULL) / t->hz;
}
