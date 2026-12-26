#include "net2/tcp64.h"

void tcp64_init(tcp64_tcb_t *t, uint32_t iss) {
    if (!t) return;
    t->state = TCP_CLOSED;
    t->snd_nxt = iss;
    t->rcv_nxt = 0;
}

int tcp64_connect(tcp64_tcb_t *t, uint8_t *out_flags) {
    if (!t || t->state != TCP_CLOSED) return -1;
    t->state = TCP_SYN_SENT;
    t->snd_nxt++;
    if (out_flags) *out_flags = TCP_SYN;
    return 0;
}

int tcp64_on_segment(tcp64_tcb_t *t, uint8_t flags, uint32_t seq, uint32_t ack, uint8_t *out_flags) {
    if (!t) return -1;
    (void)ack;
    uint8_t reply = 0;
    if (flags & TCP_RST) {
        t->state = TCP_CLOSED;
        if (out_flags) *out_flags = 0;
        return 0;
    }
    switch (t->state) {
        case TCP_LISTEN:
            if (flags & TCP_SYN) {
                t->rcv_nxt = seq + 1u;
                t->snd_nxt++;
                t->state = TCP_SYN_RCVD;
                reply = TCP_SYN | TCP_ACK;
            }
            break;
        case TCP_SYN_SENT:
            if ((flags & (TCP_SYN | TCP_ACK)) == (TCP_SYN | TCP_ACK)) {
                t->rcv_nxt = seq + 1u;
                t->state = TCP_ESTABLISHED;
                reply = TCP_ACK;
            }
            break;
        case TCP_SYN_RCVD:
            if (flags & TCP_ACK) t->state = TCP_ESTABLISHED;
            break;
        case TCP_ESTABLISHED:
            if (flags & TCP_FIN) {
                t->rcv_nxt = seq + 1u;
                t->state = TCP_CLOSE_WAIT;
                reply = TCP_ACK;
            }
            break;
        case TCP_FIN_WAIT_1:
            if (flags & TCP_ACK) t->state = TCP_TIME_WAIT;
            break;
        default:
            break;
    }
    if (out_flags) *out_flags = reply;
    return 0;
}
