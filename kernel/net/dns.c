#include "net/dns.h"
#include "net/net_buf.h"
#include "net/udp.h"

typedef struct {
    char     host[64];
    uint32_t ip_ho;
    uint32_t ttl;
    uint8_t  valid;
} dns_cache_entry_t;

static dns_cache_entry_t g_dns_cache[DNS_CACHE_SIZE];

void dns_init(void) {
    net_memset(g_dns_cache, 0, (uint32_t)sizeof(g_dns_cache));
}

static int str_eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca = (char)(ca + 32);
        if (cb >= 'A' && cb <= 'Z') cb = (char)(cb + 32);
        if (ca != cb) return 0;
        a++; b++;
    }
    return *a == *b;
}

int dns_cache_lookup(const char *host, uint32_t *out_ip_ho) {
    if (!host || !out_ip_ho) return -1;
    for (int i = 0; i < DNS_CACHE_SIZE; i++) {
        if (g_dns_cache[i].valid && str_eq_ci(g_dns_cache[i].host, host)) {
            *out_ip_ho = g_dns_cache[i].ip_ho;
            return 0;
        }
    }
    return -1;
}

void dns_cache_insert(const char *host, uint32_t ip_ho, uint32_t ttl) {
    if (!host) return;
    int slot = 0;
    for (int i = 0; i < DNS_CACHE_SIZE; i++) {
        if (!g_dns_cache[i].valid || str_eq_ci(g_dns_cache[i].host, host)) {
            slot = i;
            break;
        }
    }
    int k = 0;
    while (host[k] && k < 63) { g_dns_cache[slot].host[k] = host[k]; k++; }
    g_dns_cache[slot].host[k] = '\0';
    g_dns_cache[slot].ip_ho = ip_ho;
    g_dns_cache[slot].ttl = ttl;
    g_dns_cache[slot].valid = 1;
}

int dns_encode_name(const char *host, uint8_t *out, uint16_t max_len) {
    if (!host || !out || max_len < 2) return -1;
    uint16_t pos = 0;
    const char *p = host;
    while (*p) {
        const char *dot = p;
        while (*dot && *dot != '.') dot++;
        uint16_t lab = (uint16_t)(dot - p);
        if (lab == 0 || lab > 63 || pos + 1 + lab >= max_len) return -1;
        out[pos++] = (uint8_t)lab;
        for (uint16_t i = 0; i < lab; i++) out[pos++] = (uint8_t)p[i];
        p = (*dot == '.') ? (dot + 1) : dot;
    }
    out[pos++] = 0;
    return (int)pos;
}

int dns_build_query(const char *host, uint16_t id, uint8_t *out, uint16_t max_len) {
    if (!host || !out || max_len < sizeof(dns_hdr_t) + 6) return -1;
    dns_hdr_t *h = (dns_hdr_t *)out;
    h->id      = net_htons(id);
    h->flags   = net_htons(0x0100u);
    h->qdcount = net_htons(1u);
    h->ancount = 0;
    h->nscount = 0;
    h->arcount = 0;

    int pos = (int)sizeof(dns_hdr_t);
    int nlen = dns_encode_name(host, out + pos, (uint16_t)(max_len - pos - 4));
    if (nlen < 0) return -1;
    pos += nlen;

    out[pos++] = 0x00; out[pos++] = 0x01; /* Type A */
    out[pos++] = 0x00; out[pos++] = 0x01; /* Class IN */
    return pos;
}

static uint16_t skip_name(const uint8_t *pkt, uint16_t len, uint16_t off) {
    for (int guard = 0; guard < 64 && off < len; guard++) {
        uint8_t c = pkt[off];
        if (c == 0) return (uint16_t)(off + 1u);
        if ((c & 0xC0u) == 0xC0u) return (uint16_t)(off + 2u);
        off = (uint16_t)(off + 1u + c);
    }
    return len;
}

int dns_parse_response(const uint8_t *pkt, uint16_t len, uint32_t *out_ip_ho, uint32_t *out_ttl) {
    if (!pkt || len < sizeof(dns_hdr_t) || !out_ip_ho) return -1;
    const dns_hdr_t *h = (const dns_hdr_t *)pkt;
    uint16_t qd = net_ntohs(h->qdcount);
    uint16_t an = net_ntohs(h->ancount);
    uint16_t off = (uint16_t)sizeof(dns_hdr_t);

    for (uint16_t i = 0; i < qd; i++) {
        off = skip_name(pkt, len, off);
        if (off + 4u > len) return -1;
        off = (uint16_t)(off + 4u);
    }

    for (uint16_t i = 0; i < an; i++) {
        off = skip_name(pkt, len, off);
        if (off + 10u > len) return -1;
        uint16_t type = (uint16_t)(((uint16_t)pkt[off] << 8) | pkt[off + 1]);
        uint32_t ttl  = ((uint32_t)pkt[off + 4] << 24) | ((uint32_t)pkt[off + 5] << 16)
                      | ((uint32_t)pkt[off + 6] << 8)  | (uint32_t)pkt[off + 7];
        uint16_t rlen = (uint16_t)(((uint16_t)pkt[off + 8] << 8) | pkt[off + 9]);
        off = (uint16_t)(off + 10u);
        if (off + rlen > len) return -1;
        if (type == 1u && rlen == 4u) {
            *out_ip_ho = ((uint32_t)pkt[off] << 24) | ((uint32_t)pkt[off + 1] << 16)
                       | ((uint32_t)pkt[off + 2] << 8) | (uint32_t)pkt[off + 3];
            if (out_ttl) *out_ttl = ttl;
            return 0;
        }
        off = (uint16_t)(off + rlen);
    }
    return -2;
}

int dns_send_query(uint32_t server_ip_ho, const char *host, uint16_t id) {
    uint8_t q[256];
    int qlen = dns_build_query(host, id, q, (uint16_t)sizeof(q));
    if (qlen < 0) return -1;
    uint16_t sport = udp_alloc_ephemeral();
    return udp_send(server_ip_ho, sport, DNS_PORT, q, (uint16_t)qlen);
}
