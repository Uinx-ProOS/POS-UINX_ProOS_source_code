#include "adv/kqueue64.h"
#include <string.h>

void kqueue64_init(kqueue64_t *kq) {
    if (!kq) return;
    memset(kq, 0, sizeof(*kq));
}

int kqueue64_register(kqueue64_t *kq, uint64_t ident, int16_t filter, uint16_t flags) {
    if (!kq) return -1;
    for (int i = 0; i < KQ64_MAX; i++) {
        if (kq->events[i].used && kq->events[i].ident == ident && kq->events[i].filter == filter) {
            kq->events[i].flags = flags;
            return 0;
        }
    }
    for (int i = 0; i < KQ64_MAX; i++) {
        if (!kq->events[i].used) {
            kq->events[i].used = 1;
            kq->events[i].ident = ident;
            kq->events[i].filter = filter;
            kq->events[i].flags = flags;
            kq->events[i].data = 0;
            kq->events[i].triggered = 0;
            return 0;
        }
    }
    return -1;
}

int kqueue64_trigger(kqueue64_t *kq, uint64_t ident, int16_t filter, int64_t data) {
    if (!kq) return -1;
    for (int i = 0; i < KQ64_MAX; i++) {
        if (kq->events[i].used && kq->events[i].ident == ident && kq->events[i].filter == filter) {
            kq->events[i].data = data;
            kq->events[i].triggered = 1;
            return 0;
        }
    }
    return -1;
}

int kqueue64_poll(kqueue64_t *kq, kq64_event_t *out, int max_out) {
    if (!kq || !out || max_out <= 0) return 0;
    int n = 0;
    for (int i = 0; i < KQ64_MAX && n < max_out; i++) {
        if (kq->events[i].used && kq->events[i].triggered) {
            out[n++] = kq->events[i];
            kq->events[i].triggered = 0;
        }
    }
    return n;
}
