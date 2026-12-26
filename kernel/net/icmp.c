#include "net/icmp.h"
#include "net/ipv4.h"

static uint16_t g_last_id = 0;
static uint16_t g_last_seq = 0;
static uint32_t g_last_src = 0;
static int      g_has_reply = 0;

void icmp_init(void) {
    g_last_id = 0;
    g_last_seq = 0;
    g_last_src = 0;
    g_has_reply = 0;
}

int icmp_send_echo(uint32_t dst_ip_ho, uint16_t id, uint16_t seq,
                   const void *data, uint16_t len) {
    if ((uint32_t)sizeof(icmp_hdr_t) + len > 1400u) return -1;
    uint8_t buf[1400];
    icmp_hdr_t *h = (icmp_hdr_t *)buf;
    h->type = ICMP_TYPE_ECHO_REQUEST;
    h->code = 0;
    h->checksum = 0;
    h->id = net_htons(id);
    h->seq = net_htons(seq);
    if (data && len > 0) net_memcpy(buf + sizeof(icmp_hdr_t), data, len);
    uint16_t tot = (uint16_t)(sizeof(icmp_hdr_t) + len);
    h->checksum = net_htons(net_checksum(buf, tot));
    return ipv4_send(dst_ip_ho, IP_PROTO_ICMP, buf, tot);
}

void icmp_rx(net_if_t *iface, uint32_t src_ip_ho, uint32_t dst_ip_ho,
             const void *pkt, uint16_t len) {
    (void)iface;
    (void)dst_ip_ho;
    if (!pkt || len < sizeof(icmp_hdr_t)) return;
    if (net_checksum(pkt, len) != 0) return;

    const icmp_hdr_t *h = (const icmp_hdr_t *)pkt;
    if (h->type == ICMP_TYPE_ECHO_REQUEST) {
        uint8_t reply[1400];
        if (len > sizeof(reply)) return;
        net_memcpy(reply, pkt, len);
        icmp_hdr_t *rh = (icmp_hdr_t *)reply;
        rh->type = ICMP_TYPE_ECHO_REPLY;
        rh->checksum = 0;
        rh->checksum = net_htons(net_checksum(reply, len));
        ipv4_send(src_ip_ho, IP_PROTO_ICMP, reply, len);
    } else if (h->type == ICMP_TYPE_ECHO_REPLY) {
        g_last_id = net_ntohs(h->id);
        g_last_seq = net_ntohs(h->seq);
        g_last_src = src_ip_ho;
        g_has_reply = 1;
    }
}

int icmp_last_reply(uint16_t *out_id, uint16_t *out_seq, uint32_t *out_src_ip_ho) {
    if (!g_has_reply) return 0;
    if (out_id) *out_id = g_last_id;
    if (out_seq) *out_seq = g_last_seq;
    if (out_src_ip_ho) *out_src_ip_ho = g_last_src;
    g_has_reply = 0;
    return 1;
}
