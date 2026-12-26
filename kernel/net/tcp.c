#include "net/tcp.h"
#include "net/ipv4.h"

static tcp_conn_t g_conns[TCP_MAX_CONNS];
static uint32_t g_iss_seed = 0x10203040u;

void tcp_init(void) {
    net_memset(g_conns, 0, (uint32_t)sizeof(g_conns));
}

static uint32_t next_iss(void) {
    g_iss_seed += 64000u;
    return g_iss_seed;
}

static int tcp_send_seg(uint32_t dst_ip_ho, uint16_t sport, uint16_t dport,
                        uint32_t seq, uint32_t ack, uint8_t flags,
                        uint16_t win, const void *payload, uint16_t len) {
    if ((uint32_t)sizeof(tcp_hdr_t) + len > 1460u) return -1;
    net_if_t *nif = net_if_route(dst_ip_ho);
    if (!nif) return -2;

    uint8_t buf[1460];
    tcp_hdr_t *th = (tcp_hdr_t *)buf;
    th->src_port = net_htons(sport);
    th->dst_port = net_htons(dport);
    th->seq      = net_htonl(seq);
    th->ack      = net_htonl(ack);
    th->data_off = (uint8_t)(5u << 4);
    th->flags    = flags;
    th->window   = net_htons(win);
    th->checksum = 0;
    th->urgent   = 0;

    if (payload && len > 0) {
        net_memcpy(buf + sizeof(tcp_hdr_t), payload, len);
    }

    uint16_t tot = (uint16_t)(sizeof(tcp_hdr_t) + len);
    uint16_t csum = net_pseudo_checksum(nif->ip_addr, dst_ip_ho, IP_PROTO_TCP, buf, tot);
    th->checksum = net_htons(csum);
    return ipv4_send(dst_ip_ho, IP_PROTO_TCP, buf, tot);
}

static void rx_push(tcp_conn_t *c, const uint8_t *data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {
        if (c->rx_count >= TCP_RX_BUFSZ) break;
        c->rx_buf[c->rx_tail] = data[i];
        c->rx_tail = (uint16_t)((c->rx_tail + 1u) % TCP_RX_BUFSZ);
        c->rx_count++;
    }
}

tcp_conn_t *tcp_open(uint16_t local_port) {
    for (int i = 0; i < TCP_MAX_CONNS; i++) {
        if (!g_conns[i].used) {
            net_memset(&g_conns[i], 0, (uint32_t)sizeof(tcp_conn_t));
            g_conns[i].used = 1;
            g_conns[i].state = TCP_CLOSED;
            g_conns[i].local_port = local_port;
            g_conns[i].rcv_wnd = TCP_DEFAULT_WIN;
            g_conns[i].snd_wnd = TCP_DEFAULT_WIN;
            return &g_conns[i];
        }
    }
    return 0;
}

int tcp_listen(tcp_conn_t *c) {
    if (!c || !c->used || c->local_port == 0) return -1;
    c->state = TCP_LISTEN;
    return 0;
}

int tcp_connect(tcp_conn_t *c, uint32_t remote_ip_ho, uint16_t remote_port) {
    if (!c || !c->used || remote_port == 0) return -1;
    net_if_t *nif = net_if_route(remote_ip_ho);
    if (!nif) return -2;
    c->local_ip = nif->ip_addr;
    c->remote_ip = remote_ip_ho;
    c->remote_port = remote_port;
    c->snd_una = next_iss();
    c->snd_nxt = c->snd_una + 1u;
    c->state = TCP_SYN_SENT;
    c->rto_ticks = 100u;
    return tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                        c->snd_una, 0, TCP_FLAG_SYN, c->rcv_wnd, 0, 0);
}

int tcp_send(tcp_conn_t *c, const void *data, uint16_t len) {
    if (!c || !c->used || !data || len == 0) return -1;
    if (c->state != TCP_ESTABLISHED && c->state != TCP_CLOSE_WAIT) return -2;
    int rc = tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                          c->snd_nxt, c->rcv_nxt,
                          TCP_FLAG_PSH | TCP_FLAG_ACK, c->rcv_wnd, data, len);
    if (rc == 0) {
        c->snd_nxt += len;
        return (int)len;
    }
    return rc;
}

int tcp_recv(tcp_conn_t *c, void *out, uint16_t max_len) {
    if (!c || !c->used || !out || max_len == 0) return -1;
    uint8_t *dst = (uint8_t *)out;
    uint16_t n = 0;
    while (n < max_len && c->rx_count > 0) {
        dst[n++] = c->rx_buf[c->rx_head];
        c->rx_head = (uint16_t)((c->rx_head + 1u) % TCP_RX_BUFSZ);
        c->rx_count--;
    }
    return (int)n;
}

int tcp_close(tcp_conn_t *c) {
    if (!c || !c->used) return -1;
    if (c->state == TCP_ESTABLISHED) {
        c->state = TCP_FIN_WAIT_1;
        tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                     c->snd_nxt, c->rcv_nxt, TCP_FLAG_FIN | TCP_FLAG_ACK,
                     c->rcv_wnd, 0, 0);
        c->snd_nxt++;
        return 0;
    }
    if (c->state == TCP_CLOSE_WAIT) {
        c->state = TCP_LAST_ACK;
        tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                     c->snd_nxt, c->rcv_nxt, TCP_FLAG_FIN | TCP_FLAG_ACK,
                     c->rcv_wnd, 0, 0);
        c->snd_nxt++;
        return 0;
    }
    c->state = TCP_CLOSED;
    c->used = 0;
    return 0;
}

static tcp_conn_t *find_conn(uint32_t src_ip, uint16_t sport, uint16_t dport) {
    tcp_conn_t *listener = 0;
    for (int i = 0; i < TCP_MAX_CONNS; i++) {
        tcp_conn_t *c = &g_conns[i];
        if (!c->used) continue;
        if (c->local_port == dport && c->remote_ip == src_ip && c->remote_port == sport) {
            return c;
        }
        if (c->state == TCP_LISTEN && c->local_port == dport) {
            listener = c;
        }
    }
    return listener;
}

void tcp_rx(uint32_t src_ip_ho, uint32_t dst_ip_ho,
            const void *pkt, uint16_t len) {
    if (!pkt || len < sizeof(tcp_hdr_t)) return;
    const uint8_t *bytes = (const uint8_t *)pkt;
    const tcp_hdr_t *th = (const tcp_hdr_t *)bytes;
    uint16_t hlen = (uint16_t)(((th->data_off >> 4) & 0x0Fu) * 4u);
    if (hlen < sizeof(tcp_hdr_t) || hlen > len) return;

    uint16_t sport = net_ntohs(th->src_port);
    uint16_t dport = net_ntohs(th->dst_port);
    uint32_t seq   = net_ntohl(th->seq);
    uint32_t ack   = net_ntohl(th->ack);
    uint8_t  flags = th->flags;
    const uint8_t *payload = bytes + hlen;
    uint16_t plen = (uint16_t)(len - hlen);

    tcp_conn_t *c = find_conn(src_ip_ho, sport, dport);
    if (!c) {
        if (!(flags & TCP_FLAG_RST)) {
            tcp_send_seg(src_ip_ho, dport, sport, ack, seq + 1u,
                         TCP_FLAG_RST | TCP_FLAG_ACK, 0, 0, 0);
        }
        return;
    }

    if (flags & TCP_FLAG_RST) {
        c->state = TCP_CLOSED;
        c->used = 0;
        return;
    }

    switch (c->state) {
        case TCP_LISTEN:
            if (flags & TCP_FLAG_SYN) {
                c->local_ip = dst_ip_ho;
                c->remote_ip = src_ip_ho;
                c->remote_port = sport;
                c->rcv_nxt = seq + 1u;
                c->snd_una = next_iss();
                c->snd_nxt = c->snd_una + 1u;
                c->state = TCP_SYN_RECEIVED;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_una, c->rcv_nxt, TCP_FLAG_SYN | TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            }
            break;

        case TCP_SYN_SENT:
            if ((flags & (TCP_FLAG_SYN | TCP_FLAG_ACK)) == (TCP_FLAG_SYN | TCP_FLAG_ACK)) {
                c->rcv_nxt = seq + 1u;
                c->snd_una = ack;
                c->state = TCP_ESTABLISHED;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_nxt, c->rcv_nxt, TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            }
            break;

        case TCP_SYN_RECEIVED:
            if (flags & TCP_FLAG_ACK) {
                c->snd_una = ack;
                c->state = TCP_ESTABLISHED;
            }
            break;

        case TCP_ESTABLISHED:
            if (flags & TCP_FLAG_ACK) c->snd_una = ack;
            if (plen > 0) {
                rx_push(c, payload, plen);
                c->rcv_nxt += plen;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_nxt, c->rcv_nxt, TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            }
            if (flags & TCP_FLAG_FIN) {
                c->rcv_nxt++;
                c->state = TCP_CLOSE_WAIT;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_nxt, c->rcv_nxt, TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            }
            break;

        case TCP_FIN_WAIT_1:
            if (flags & TCP_FLAG_FIN) {
                c->rcv_nxt++;
                c->state = (flags & TCP_FLAG_ACK) ? TCP_TIME_WAIT : TCP_CLOSING;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_nxt, c->rcv_nxt, TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            } else if (flags & TCP_FLAG_ACK) {
                c->state = TCP_FIN_WAIT_2;
            }
            break;

        case TCP_FIN_WAIT_2:
            if (flags & TCP_FLAG_FIN) {
                c->rcv_nxt++;
                c->state = TCP_TIME_WAIT;
                c->rto_ticks = 200u;
                tcp_send_seg(c->remote_ip, c->local_port, c->remote_port,
                             c->snd_nxt, c->rcv_nxt, TCP_FLAG_ACK,
                             c->rcv_wnd, 0, 0);
            }
            break;

        case TCP_CLOSING:
        case TCP_LAST_ACK:
            if (flags & TCP_FLAG_ACK) {
                c->state = TCP_CLOSED;
                c->used = 0;
            }
            break;

        default:
            break;
    }
}

void tcp_tick(void) {
    for (int i = 0; i < TCP_MAX_CONNS; i++) {
        tcp_conn_t *c = &g_conns[i];
        if (!c->used) continue;
        if (c->state == TCP_TIME_WAIT) {
            if (c->rto_ticks > 0) c->rto_ticks--;
            if (c->rto_ticks == 0) {
                c->state = TCP_CLOSED;
                c->used = 0;
            }
        }
    }
}
