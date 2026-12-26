#ifndef PROOS_NET2_TCP64_H
#define PROOS_NET2_TCP64_H

#include <stdint.h>

#define TCP_FIN 0x01u
#define TCP_SYN 0x02u
#define TCP_RST 0x04u
#define TCP_ACK 0x10u

typedef enum {
    TCP_CLOSED = 0,
    TCP_LISTEN,
    TCP_SYN_SENT,
    TCP_SYN_RCVD,
    TCP_ESTABLISHED,
    TCP_FIN_WAIT_1,
    TCP_CLOSE_WAIT,
    TCP_LAST_ACK,
    TCP_TIME_WAIT
} tcp64_state_t;

typedef struct {
    tcp64_state_t state;
    uint32_t      snd_nxt;
    uint32_t      rcv_nxt;
} tcp64_tcb_t;

void tcp64_init(tcp64_tcb_t *t, uint32_t iss);
int  tcp64_connect(tcp64_tcb_t *t, uint8_t *out_flags);
int  tcp64_on_segment(tcp64_tcb_t *t, uint8_t flags, uint32_t seq, uint32_t ack, uint8_t *out_flags);

#endif
