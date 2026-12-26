#include "lib/cmdline64.h"

static int tok_eq(const char *a, int alen, const char *b) {
    int i = 0;
    while (i < alen && b[i]) {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (i == alen) && (b[i] == '\0');
}

int cmdline64_has_flag(const char *cmdline, const char *flag) {
    if (!cmdline || !flag) return 0;
    const char *p = cmdline;
    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        const char *start = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        if (tok_eq(start, (int)(p - start), flag)) return 1;
    }
    return 0;
}

int cmdline64_get_kv(const char *cmdline, const char *key, char *out_val, int max_len) {
    if (!cmdline || !key || !out_val || max_len <= 0) return -1;
    const char *p = cmdline;
    while (*p) {
        while (*p == ' ' || *p == '\t') p++;
        const char *start = p;
        while (*p && *p != ' ' && *p != '\t') p++;
        int len = (int)(p - start);
        int eq = -1;
        for (int i = 0; i < len; i++) {
            if (start[i] == '=') { eq = i; break; }
        }
        if (eq > 0 && tok_eq(start, eq, key)) {
            int vlen = len - eq - 1;
            if (vlen >= max_len) vlen = max_len - 1;
            for (int i = 0; i < vlen; i++) out_val[i] = start[eq + 1 + i];
            out_val[vlen] = '\0';
            return vlen;
        }
    }
    return -1;
}
