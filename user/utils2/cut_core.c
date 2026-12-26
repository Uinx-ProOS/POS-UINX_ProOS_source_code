#include "utils2/cut_core.h"

int cut_field(const char *line, char delim, int field_1based, char *out, size_t out_sz) {
    if (!line || !out || out_sz == 0 || field_1based < 1) return -1;
    int cur = 1;
    const char *p = line;
    while (*p && cur < field_1based) {
        if (*p == delim) cur++;
        p++;
    }
    if (cur != field_1based) { out[0] = '\0'; return -1; }
    size_t n = 0;
    while (*p && *p != delim && *p != '\n' && n + 1 < out_sz) {
        out[n++] = *p++;
    }
    out[n] = '\0';
    return (int)n;
}
