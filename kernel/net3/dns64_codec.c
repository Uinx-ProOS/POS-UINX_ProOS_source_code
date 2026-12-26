#include "net3/dns64_codec.h"
#include <string.h>

int dns64_encode_qname(const char *host, uint8_t *out, size_t cap) {
    if (!host || !out) return -1;
    size_t o = 0;
    const char *p = host;
    while (*p) {
        const char *dot = strchr(p, '.');
        size_t l = dot ? (size_t)(dot - p) : strlen(p);
        if (l == 0 || l > 63u || o + 1u + l >= cap) return -1;
        out[o++] = (uint8_t)l;
        memcpy(out + o, p, l);
        o += l;
        if (!dot) break;
        p = dot + 1;
    }
    if (o >= cap) return -1;
    out[o++] = 0;
    return (int)o;
}

int dns64_decode_qname(const uint8_t *buf, size_t len, size_t off, char *host, size_t cap) {
    if (!buf || !host || cap == 0 || off >= len) return -1;
    size_t i = off, o = 0;
    while (i < len) {
        uint8_t l = buf[i++];
        if (l == 0) { host[o] = '\0'; return (int)(i - off); }
        if (i + l > len || o + l + 1u >= cap) return -1;
        if (o > 0) host[o++] = '.';
        memcpy(host + o, buf + i, l);
        o += l;
        i += l;
    }
    return -1;
}
