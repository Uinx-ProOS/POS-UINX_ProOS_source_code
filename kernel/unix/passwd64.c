#include "unix/passwd64.h"

static uint32_t p_u32(const char *s, int len) {
    uint32_t v = 0;
    for (int i = 0; i < len && s[i] >= '0' && s[i] <= '9'; i++) {
        v = v * 10u + (uint32_t)(s[i] - '0');
    }
    return v;
}

static void copy_n(char *dst, const char *src, int len, int max_len) {
    int n = (len < max_len - 1) ? len : (max_len - 1);
    for (int i = 0; i < n; i++) dst[i] = src[i];
    dst[n] = '\0';
}

int passwd64_parse_line(const char *line, passwd_entry_t *out) {
    if (!line || !out) return -1;
    const char *fields[7];
    int flen[7];
    int f = 0;
    const char *p = line;
    fields[0] = p;
    while (*p && *p != '\n' && f < 7) {
        if (*p == ':') {
            flen[f] = (int)(p - fields[f]);
            f++;
            if (f < 7) fields[f] = p + 1;
        }
        p++;
    }
    if (f < 7) {
        flen[f] = (int)(p - fields[f]);
        f++;
    }
    if (f < 7) return -2;

    copy_n(out->name,  fields[0], flen[0], (int)sizeof(out->name));
    out->uid = p_u32(fields[2], flen[2]);
    out->gid = p_u32(fields[3], flen[3]);
    copy_n(out->home,  fields[5], flen[5], (int)sizeof(out->home));
    copy_n(out->shell, fields[6], flen[6], (int)sizeof(out->shell));
    return 0;
}
