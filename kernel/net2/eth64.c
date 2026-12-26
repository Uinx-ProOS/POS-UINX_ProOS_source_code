#include "net2/eth64.h"
#include <string.h>

int eth64_encode(uint8_t *buf, uint32_t cap, const eth64_hdr_t *h, const uint8_t *payload, uint32_t plen) {
    if (!buf || !h || cap < ETH64_HDR_LEN + plen) return -1;
    memcpy(buf, h->dst, 6);
    memcpy(buf + 6, h->src, 6);
    buf[12] = (uint8_t)(h->ethertype >> 8);
    buf[13] = (uint8_t)(h->ethertype & 0xFFu);
    if (payload && plen) memcpy(buf + ETH64_HDR_LEN, payload, plen);
    return (int)(ETH64_HDR_LEN + plen);
}

int eth64_decode(const uint8_t *buf, uint32_t len, eth64_hdr_t *out, const uint8_t **payload, uint32_t *plen) {
    if (!buf || !out || len < ETH64_HDR_LEN) return -1;
    memcpy(out->dst, buf, 6);
    memcpy(out->src, buf + 6, 6);
    out->ethertype = (uint16_t)(((uint16_t)buf[12] << 8) | buf[13]);
    if (payload) *payload = buf + ETH64_HDR_LEN;
    if (plen) *plen = len - ETH64_HDR_LEN;
    return 0;
}

int eth64_mac_eq(const uint8_t a[6], const uint8_t b[6]) {
    return memcmp(a, b, 6) == 0;
}
