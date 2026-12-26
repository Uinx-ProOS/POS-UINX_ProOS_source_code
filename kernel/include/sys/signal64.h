#ifndef PROOS_SYS_SIGNAL64_H
#define PROOS_SYS_SIGNAL64_H

#include <stdint.h>

#define SIG64_MAX 32
#define SIG64_KILL 9
#define SIG64_STOP 19
#define SIG64_CONT 18
#define SIG64_TERM 15
#define SIG64_INT  2

typedef void (*sig64_handler_t)(int sig);

typedef struct {
    uint32_t        pending;
    uint32_t        blocked;
    sig64_handler_t handlers[SIG64_MAX];
    int             last_delivered;
    int             killed;
} sig64_state_t;

void sig64_init(sig64_state_t *st);
int  sig64_set_handler(sig64_state_t *st, int sig, sig64_handler_t fn);
int  sig64_raise(sig64_state_t *st, int sig);
int  sig64_set_mask(sig64_state_t *st, uint32_t mask);
int  sig64_deliver_pending(sig64_state_t *st);

#endif
