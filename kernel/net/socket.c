#include "net/socket.h"
#include "net/tcp.h"
#include "net/udp.h"
#include "net/net_buf.h"

typedef struct {
    uint8_t     used;
    int         type;
    uint16_t    local_port;
    uint32_t    remote_ip;
    uint16_t    remote_port;
    tcp_conn_t *tcp;
} ksocket_t;

static ksocket_t g_socks[MAX_KSOCKETS];

void ksocket_init(void) {
    net_memset(g_socks, 0, (uint32_t)sizeof(g_socks));
}

int ksocket(int domain, int type, int proto) {
    (void)proto;
    if (domain != AF_INET) return -1;
    if (type != SOCK_STREAM && type != SOCK_DGRAM) return -1;
    for (int i = 0; i < MAX_KSOCKETS; i++) {
        if (!g_socks[i].used) {
            net_memset(&g_socks[i], 0, (uint32_t)sizeof(ksocket_t));
            g_socks[i].used = 1;
            g_socks[i].type = type;
            return i;
        }
    }
    return -2;
}

static ksocket_t *get_sock(int fd) {
    if (fd < 0 || fd >= MAX_KSOCKETS || !g_socks[fd].used) return 0;
    return &g_socks[fd];
}

int kbind(int fd, uint32_t ip_ho, uint16_t port) {
    (void)ip_ho;
    ksocket_t *s = get_sock(fd);
    if (!s || port == 0) return -1;
    s->local_port = port;
    if (s->type == SOCK_STREAM) {
        s->tcp = tcp_open(port);
        if (!s->tcp) return -2;
    }
    return 0;
}

int klisten(int fd, int backlog) {
    (void)backlog;
    ksocket_t *s = get_sock(fd);
    if (!s || s->type != SOCK_STREAM || !s->tcp) return -1;
    return tcp_listen(s->tcp);
}

int kconnect(int fd, uint32_t ip_ho, uint16_t port) {
    ksocket_t *s = get_sock(fd);
    if (!s || port == 0) return -1;
    s->remote_ip = ip_ho;
    s->remote_port = port;
    if (s->type == SOCK_STREAM) {
        if (!s->local_port) s->local_port = udp_alloc_ephemeral();
        if (!s->tcp) s->tcp = tcp_open(s->local_port);
        if (!s->tcp) return -2;
        return tcp_connect(s->tcp, ip_ho, port);
    }
    return 0;
}

int ksend(int fd, const void *buf, uint16_t len) {
    ksocket_t *s = get_sock(fd);
    if (!s || !buf) return -1;
    if (s->type == SOCK_STREAM) {
        if (!s->tcp) return -2;
        return tcp_send(s->tcp, buf, len);
    }
    if (!s->local_port) s->local_port = udp_alloc_ephemeral();
    return udp_send(s->remote_ip, s->local_port, s->remote_port, buf, len);
}

int krecv(int fd, void *buf, uint16_t max_len) {
    ksocket_t *s = get_sock(fd);
    if (!s || !buf) return -1;
    if (s->type == SOCK_STREAM && s->tcp) {
        return tcp_recv(s->tcp, buf, max_len);
    }
    return 0;
}

int kclose(int fd) {
    ksocket_t *s = get_sock(fd);
    if (!s) return -1;
    if (s->type == SOCK_STREAM && s->tcp) {
        tcp_close(s->tcp);
        s->tcp = 0;
    } else if (s->type == SOCK_DGRAM && s->local_port) {
        udp_unbind(s->local_port);
    }
    s->used = 0;
    return 0;
}
