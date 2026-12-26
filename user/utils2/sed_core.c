#include "utils2/sed_core.h"
#include <string.h>

int sed_subst(const char *line, const char *pat, const char *rep, int global, char *out, size_t out_sz) {
    if (!line || !pat || !rep || !out || out_sz == 0) return -1;
    size_t pl = strlen(pat), rl = strlen(rep);
    if (pl == 0) return -1;
    const char *p = line;
    size_t o = 0;
    int replaced = 0;
    while (*p && o + 1 < out_sz) {
        if ((!replaced || global) && strncmp(p, pat, pl) == 0) {
            size_t cp = (o + rl < out_sz) ? rl : (out_sz - 1u - o);
            memcpy(out + o, rep, cp);
            o += cp;
            p += pl;
            replaced++;
        } else {
            out[o++] = *p++;
        }
    }
    out[o] = '\0';
    return replaced;
}
