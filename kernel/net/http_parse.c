#include "net/http_parse.h"

static int find_body_offset(const char *raw, uint32_t len, uint32_t *out_off) {
    for (uint32_t i = 0; i + 3 < len; i++) {
        if (raw[i] == '\r' && raw[i+1] == '\n' && raw[i+2] == '\r' && raw[i+3] == '\n') {
            *out_off = i + 4u;
            return 0;
        }
    }
    return -1;
}

static int32_t parse_int(const char *s) {
    int32_t v = 0;
    while (*s == ' ' || *s == '\t') s++;
    while (*s >= '0' && *s <= '9') { v = v * 10 + (*s - '0'); s++; }
    return v;
}

static int ci_starts(const char *s, const char *p) {
    while (*p) {
        char a = *s, b = *p;
        if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
        if (b >= 'A' && b <= 'Z') b = (char)(b + 32);
        if (a != b) return 0;
        s++; p++;
    }
    return 1;
}

static int32_t scan_content_length(const char *raw, uint32_t hdr_len) {
    for (uint32_t i = 0; i + 15 < hdr_len; i++) {
        if ((i == 0 || raw[i-1] == '\n') && ci_starts(raw + i, "content-length:")) {
            return parse_int(raw + i + 15);
        }
    }
    return -1;
}

int http_parse_request(const char *raw, uint32_t len, http_msg_t *out) {
    if (!raw || !out || len < 14) return -1;
    uint32_t m = 0, p = 0;
    while (m < len && raw[m] != ' ' && m < 11) { out->method[m] = raw[m]; m++; }
    out->method[m] = '\0';
    if (m >= len || raw[m] != ' ') return -2;
    uint32_t i = m + 1;
    while (i < len && raw[i] != ' ' && p < 127) { out->path[p++] = raw[i++]; }
    out->path[p] = '\0';
    out->status_code = 0;
    uint32_t body_off = len;
    find_body_offset(raw, len, &body_off);
    out->body_offset = body_off;
    out->content_length = scan_content_length(raw, body_off);
    return 0;
}

int http_parse_response(const char *raw, uint32_t len, http_msg_t *out) {
    if (!raw || !out || len < 12) return -1;
    if (!ci_starts(raw, "HTTP/1.")) return -2;
    uint32_t i = 0;
    while (i < len && raw[i] != ' ') i++;
    if (i >= len) return -3;
    out->status_code = (int)parse_int(raw + i + 1);
    out->method[0] = '\0';
    out->path[0] = '\0';
    uint32_t body_off = len;
    find_body_offset(raw, len, &body_off);
    out->body_offset = body_off;
    out->content_length = scan_content_length(raw, body_off);
    return 0;
}
