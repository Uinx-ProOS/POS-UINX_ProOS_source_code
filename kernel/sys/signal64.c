#include "sys/signal64.h"
#include <string.h>

void sig64_init(sig64_state_t *st) {
    if (!st) return;
    memset(st, 0, sizeof(*st));
}

int sig64_set_handler(sig64_state_t *st, int sig, sig64_handler_t fn) {
    if (!st || sig <= 0 || sig >= SIG64_MAX) return -1;
    if (sig == SIG64_KILL || sig == SIG64_STOP) return -1;
    st->handlers[sig] = fn;
    return 0;
}

int sig64_raise(sig64_state_t *st, int sig) {
    if (!st || sig <= 0 || sig >= SIG64_MAX) return -1;
    st->pending |= (1u << sig);
    return 0;
}

int sig64_set_mask(sig64_state_t *st, uint32_t mask) {
    if (!st) return -1;
    mask &= ~(1u << SIG64_KILL);
    mask &= ~(1u << SIG64_STOP);
    st->blocked = mask;
    return 0;
}

int sig64_deliver_pending(sig64_state_t *st) {
    if (!st) return 0;
    int delivered = 0;
    uint32_t deliverable = st->pending & ~st->blocked;
    for (int sig = 1; sig < SIG64_MAX; sig++) {
        uint32_t bit = 1u << sig;
        if (!(deliverable & bit)) continue;
        st->pending &= ~bit;
        st->last_delivered = sig;
        if (sig == SIG64_KILL) {
            st->killed = 1;
        } else if (st->handlers[sig]) {
            st->handlers[sig](sig);
        } else if (sig == SIG64_TERM || sig == SIG64_INT) {
            st->killed = 1;
        }
        delivered++;
    }
    return delivered;
}
