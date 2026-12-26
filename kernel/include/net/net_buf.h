#ifndef PROOS_NET_BUF_H
#define PROOS_NET_BUF_H

#include <stdint.h>

#define NET_BUF_POOL_SIZE 64
#define NET_BUF_CAPACITY  1600
#define NET_BUF_HEADROOM  128

typedef struct {
    uint8_t  data[NET_BUF_CAPACITY];
    uint16_t head;
    uint16_t tail;
    uint8_t  in_use;
} net_buf_t;

void       net_buf_pool_init(void);
net_buf_t *net_buf_alloc(uint16_t headroom);
void       net_buf_free(net_buf_t *buf);

uint16_t   net_buf_len(const net_buf_t *buf);
uint8_t   *net_buf_data(net_buf_t *buf);
uint8_t   *net_buf_push(net_buf_t *buf, uint16_t bytes);
uint8_t   *net_buf_pull(net_buf_t *buf, uint16_t bytes);
uint8_t   *net_buf_put(net_buf_t *buf, uint16_t bytes);

static inline uint16_t net_htons(uint16_t v) {
    return (uint16_t)((v >> 8) | (v << 8));
}
static inline uint16_t net_ntohs(uint16_t v) { return net_htons(v); }

static inline uint32_t net_htonl(uint32_t v) {
    return ((v & 0x000000FFu) << 24)
         | ((v & 0x0000FF00u) << 8)
         | ((v & 0x00FF0000u) >> 8)
         | ((v & 0xFF000000u) >> 24);
}
static inline uint32_t net_ntohl(uint32_t v) { return net_htonl(v); }

static inline uint32_t net_ip4(uint8_t a, uint8_t b, uint8_t c, uint8_t d) {
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)c << 8) | (uint32_t)d;
}

uint16_t net_checksum(const void *data, uint16_t len);
uint16_t net_pseudo_checksum(uint32_t src_ip_ho, uint32_t dst_ip_ho,
                             uint8_t proto, const void *payload, uint16_t len);

void net_memcpy(void *dst, const void *src, uint32_t n);
void net_memset(void *dst, uint8_t val, uint32_t n);
int  net_memcmp(const void *a, const void *b, uint32_t n);

int  net_parse_ip4(const char *str, uint32_t *out_ip_ho);
void net_format_ip4(uint32_t ip_ho, char out[16]);
void net_format_mac(const uint8_t mac[6], char out[18]);

#endif
