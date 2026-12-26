#include "lib/ini64.h"

static int trim_eq(const char *a, int alen, const char *b) {
    int s = 0, e = alen;
    while (s < e && (a[s] == ' ' || a[s] == '\t')) s++;
    while (e > s && (a[e-1] == ' ' || a[e-1] == '\t' || a[e-1] == '\r')) e--;
    int i = 0;
    while (s + i < e && b[i]) {
        if (a[s + i] != b[i]) return 0;
        i++;
    }
    return (s + i == e) && (b[i] == '\0');
}

int ini64_get(const char *text, const char *section, const char *key,
              char *out_val, int max_len) {
    if (!text || !key || !out_val || max_len <= 0) return -1;
    int in_sec = (section == 0 || section[0] == '\0');
    const char *p = text;
    while (*p) {
        const char *ls = p;
        while (*p && *p != '\n') p++;
        int llen = (int)(p - ls);
        if (*p == '\n') p++;
        while (llen > 0 && (*ls == ' ' || *ls == '\t')) { ls++; llen--; }
        if (llen == 0 || *ls == '#' || *ls == ';') continue;
        if (*ls == '[') {
            int close = -1;
            for (int i = 1; i < llen; i++) {
                if (ls[i] == ']') { close = i; break; }
            }
            if (close > 0) {
                in_sec = (section && trim_eq(ls + 1, close - 1, section));
            }
            continue;
        }
        if (!in_sec) continue;
        int eq = -1;
        for (int i = 0; i < llen; i++) {
            if (ls[i] == '=') { eq = i; break; }
        }
        if (eq > 0 && trim_eq(ls, eq, key)) {
            int s = eq + 1, e = llen;
            while (s < e && (ls[s] == ' ' || ls[s] == '\t')) s++;
            while (e > s && (ls[e-1] == ' ' || ls[e-1] == '\t' || ls[e-1] == '\r')) e--;
            int n = e - s;
            if (n >= max_len) n = max_len - 1;
            for (int i = 0; i < n; i++) out_val[i] = ls[s + i];
            out_val[n] = '\0';
            return n;
        }
    }
    return -1;
}
