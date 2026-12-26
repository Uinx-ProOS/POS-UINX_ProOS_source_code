#include "net/net_buf.h"

static net_buf_t g_pool[NET_BUF_POOL_SIZE];

void net_memcpy(void *dst, const void *src, uint32_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (uint32_t i = 0; i < n; i++) d[i] = s[i];
}

void net_memset(void *dst, uint8_t val, uint32_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (uint32_t i = 0; i < n; i++) d[i] = val;
}

int net_memcmp(const void *a, const void *b, uint32_t n) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    for (uint32_t i = 0; i < n; i++) {
        if (pa[i] != pb[i]) return (int)pa[i] - (int)pb[i];
    }
    return 0;
}

void net_buf_pool_init(void) {
    net_memset(g_pool, 0, (uint32_t)sizeof(g_pool));
}

net_buf_t *net_buf_alloc(uint16_t headroom) {
    if (headroom >= NET_BUF_CAPACITY) headroom = NET_BUF_HEADROOM;
    for (int i = 0; i < NET_BUF_POOL_SIZE; i++) {
        if (!g_pool[i].in_use) {
            g_pool[i].in_use = 1;
            g_pool[i].head = headroom;
            g_pool[i].tail = headroom;
            return &g_pool[i];
        }
    }
    return 0;
}

void net_buf_free(net_buf_t *buf) {
    if (!buf) return;
    buf->in_use = 0;
    buf->head = 0;
    buf->tail = 0;
}

uint16_t net_buf_len(const net_buf_t *buf) {
    if (!buf || buf->tail < buf->head) return 0;
    return (uint16_t)(buf->tail - buf->head);
}

uint8_t *net_buf_data(net_buf_t *buf) {
    if (!buf) return 0;
    return &buf->data[buf->head];
}

uint8_t *net_buf_push(net_buf_t *buf, uint16_t bytes) {
    if (!buf || buf->head < bytes) return 0;
    buf->head = (uint16_t)(buf->head - bytes);
    return &buf->data[buf->head];
}

uint8_t *net_buf_pull(net_buf_t *buf, uint16_t bytes) {
    if (!buf || (uint16_t)(buf->tail - buf->head) < bytes) return 0;
    uint8_t *old = &buf->data[buf->head];
    buf->head = (uint16_t)(buf->head + bytes);
    return old;
}

uint8_t *net_buf_put(net_buf_t *buf, uint16_t bytes) {
    if (!buf || (uint32_t)buf->tail + bytes > NET_BUF_CAPACITY) return 0;
    uint8_t *p = &buf->data[buf->tail];
    buf->tail = (uint16_t)(buf->tail + bytes);
    return p;
}

static uint32_t csum_add(uint32_t sum, const uint8_t *p, uint16_t len) {
    uint16_t i = 0;
    while (i + 1 < len) {
        sum += ((uint32_t)p[i] << 8) | (uint32_t)p[i + 1];
        i = (uint16_t)(i + 2);
    }
    if (i < len) {
        sum += ((uint32_t)p[i] << 8);
    }
    return sum;
}

static uint16_t csum_finish(uint32_t sum) {
    while (sum >> 16) {
        sum = (sum & 0xFFFFu) + (sum >> 16);
    }
    return (uint16_t)(~sum & 0xFFFFu);
}

uint16_t net_checksum(const void *data, uint16_t len) {
    uint32_t sum = csum_add(0, (const uint8_t *)data, len);
    return csum_finish(sum);
}

uint16_t net_pseudo_checksum(uint32_t src_ip_ho, uint32_t dst_ip_ho,
                             uint8_t proto, const void *payload, uint16_t len) {
    uint32_t sum = 0;
    sum += (src_ip_ho >> 16) & 0xFFFFu;
    sum += src_ip_ho & 0xFFFFu;
    sum += (dst_ip_ho >> 16) & 0xFFFFu;
    sum += dst_ip_ho & 0xFFFFu;
    sum += (uint32_t)proto;
    sum += (uint32_t)len;
    sum = csum_add(sum, (const uint8_t *)payload, len);
    return csum_finish(sum);
}

int net_parse_ip4(const char *str, uint32_t *out_ip_ho) {
    if (!str || !out_ip_ho) return -1;
    uint32_t parts[4] = {0, 0, 0, 0};
    int part = 0;
    int digits = 0;

    for (const char *p = str; ; p++) {
        if (*p >= '0' && *p <= '9') {
            parts[part] = parts[part] * 10u + (uint32_t)(*p - '0');
            if (parts[part] > 255u) return -1;
            digits++;
        } else if (*p == '.' || *p == '\0') {
            if (digits == 0) return -1;
            if (*p == '\0') break;
            part++;
            if (part >= 4) return -1;
            digits = 0;
        } else {
            return -1;
        }
    }
    if (part != 3) return -1;
    *out_ip_ho = (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3];
    return 0;
}

static char *write_u8(char *p, uint8_t v) {
    if (v >= 100) *p++ = (char)('0' + (v / 100));
    if (v >= 10)  *p++ = (char)('0' + ((v / 10) % 10));
    *p++ = (char)('0' + (v % 10));
    return p;
}

void net_format_ip4(uint32_t ip_ho, char out[16]) {
    char *p = out;
    p = write_u8(p, (uint8_t)((ip_ho >> 24) & 0xFFu)); *p++ = '.';
    p = write_u8(p, (uint8_t)((ip_ho >> 16) & 0xFFu)); *p++ = '.';
    p = write_u8(p, (uint8_t)((ip_ho >> 8)  & 0xFFu)); *p++ = '.';
    p = write_u8(p, (uint8_t)(ip_ho & 0xFFu));
    *p = '\0';
}

void net_format_mac(const uint8_t mac[6], char out[18]) {
    static const char hex[] = "0123456789abcdef";
    int k = 0;
    for (int i = 0; i < 6; i++) {
        out[k++] = hex[(mac[i] >> 4) & 0x0Fu];
        out[k++] = hex[mac[i] & 0x0Fu];
        if (i < 5) out[k++] = ':';
    }
    out[k] = '\0';
}
