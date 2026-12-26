#ifndef PROOS_NET_TCP_H
#define PROOS_NET_TCP_H

#include <stdint.h>

#define TCP_FLAG_FIN  0x01u
#define TCP_FLAG_SYN  0x02u
#define TCP_FLAG_RST  0x04u
#define TCP_FLAG_PSH  0x08u
#define TCP_FLAG_ACK  0x10u
#define TCP_FLAG_URG  0x20u

#define TCP_MAX_CONNS 16
#define TCP_RX_BUFSZ  4096u
#define TCP_DEFAULT_WIN 4096u

typedef enum {
    TCP_CLOSED = 0,
    TCP_LISTEN,
    TCP_SYN_SENT,
    TCP_SYN_RECEIVED,
    TCP_ESTABLISHED,
    TCP_FIN_WAIT_1,
    TCP_FIN_WAIT_2,
    TCP_CLOSE_WAIT,
    TCP_CLOSING,
    TCP_LAST_ACK,
    TCP_TIME_WAIT
} tcp_state_t;

typedef struct __attribute__((packed)) {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq;
    uint32_t ack;
    uint8_t  data_off;
    uint8_t  flags;
    uint16_t window;
    uint16_t checksum;
    uint16_t urgent;
} tcp_hdr_t;

typedef struct {
    uint8_t     used;
    tcp_state_t state;
    uint32_t    local_ip;
    uint16_t    local_port;
    uint32_t    remote_ip;
    uint16_t    remote_port;
    uint32_t    snd_una;
    uint32_t    snd_nxt;
    uint32_t    rcv_nxt;
    uint16_t    snd_wnd;
    uint16_t    rcv_wnd;
    uint32_t    rto_ticks;
    uint8_t     rx_buf[TCP_RX_BUFSZ];
    uint16_t    rx_head;
    uint16_t    rx_tail;
    uint16_t    rx_count;
} tcp_conn_t;

void        tcp_init(void);
tcp_conn_t *tcp_open(uint16_t local_port);
int         tcp_listen(tcp_conn_t *c);
int         tcp_connect(tcp_conn_t *c, uint32_t remote_ip_ho, uint16_t remote_port);
int         tcp_send(tcp_conn_t *c, const void *data, uint16_t len);
int         tcp_recv(tcp_conn_t *c, void *out, uint16_t max_len);
int         tcp_close(tcp_conn_t *c);
void        tcp_rx(uint32_t src_ip_ho, uint32_t dst_ip_ho,
                   const void *pkt, uint16_t len);
void        tcp_tick(void);

#endif
