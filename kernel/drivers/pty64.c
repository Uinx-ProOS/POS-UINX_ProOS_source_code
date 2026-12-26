#include "drivers/pty64.h"
#include <string.h>

void pty64_init(pty64_t *p) {
    if (!p) return;
    memset(p, 0, sizeof(*p));
    p->canon = 1;
    p->echo = 1;
}

static void push_s2m(pty64_t *p, uint8_t b) {
    if (p->s2m_len < PTY64_SZ) p->s2m[p->s2m_len++] = b;
}

static void push_m2s(pty64_t *p, uint8_t b) {
    if (p->m2s_len < PTY64_SZ) p->m2s[p->m2s_len++] = b;
}

int pty64_master_write(pty64_t *p, const char *data, uint16_t len) {
    if (!p || !data) return -1;
    for (uint16_t i = 0; i < len; i++) {
        uint8_t ch = (uint8_t)data[i];
        if (!p->canon) {
            push_m2s(p, ch);
            if (p->echo) push_s2m(p, ch);
            continue;
        }
        if (ch == '\b' || ch == 127u) {
            if (p->line_len > 0) {
                p->line_len--;
                if (p->echo) { push_s2m(p, '\b'); push_s2m(p, ' '); push_s2m(p, '\b'); }
            }
        } else {
            if (p->line_len < PTY64_SZ) p->line[p->line_len++] = ch;
            if (p->echo) push_s2m(p, ch);
            if (ch == '\n') {
                for (uint16_t j = 0; j < p->line_len; j++) push_m2s(p, p->line[j]);
                p->line_len = 0;
            }
        }
    }
    return (int)len;
}

int pty64_slave_read(pty64_t *p, char *dst, uint16_t max_len) {
    if (!p || !dst) return -1;
    uint16_t n = p->m2s_len < max_len ? p->m2s_len : max_len;
    if (n) {
        memcpy(dst, p->m2s, n);
        memmove(p->m2s, p->m2s + n, (size_t)(p->m2s_len - n));
        p->m2s_len = (uint16_t)(p->m2s_len - n);
    }
    return (int)n;
}

int pty64_master_read(pty64_t *p, char *dst, uint16_t max_len) {
    if (!p || !dst) return -1;
    uint16_t n = p->s2m_len < max_len ? p->s2m_len : max_len;
    if (n) {
        memcpy(dst, p->s2m, n);
        memmove(p->s2m, p->s2m + n, (size_t)(p->s2m_len - n));
        p->s2m_len = (uint16_t)(p->s2m_len - n);
    }
    return (int)n;
}
