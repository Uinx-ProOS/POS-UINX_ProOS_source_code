#include "unix/path64.h"

int unix_path_normalize(const char *in, char *out, int max_len) {
    if (!in || !out || max_len < 2) return -1;
    char segs[32][64];
    int nsegs = 0;
    int abs = (in[0] == '/');
    const char *p = in;

    while (*p) {
        while (*p == '/') p++;
        if (!*p) break;
        const char *start = p;
        while (*p && *p != '/') p++;
        int len = (int)(p - start);
        if (len == 1 && start[0] == '.') continue;
        if (len == 2 && start[0] == '.' && start[1] == '.') {
            if (nsegs > 0) nsegs--;
            continue;
        }
        if (nsegs < 32) {
            int k = (len < 63) ? len : 63;
            for (int i = 0; i < k; i++) segs[nsegs][i] = start[i];
            segs[nsegs][k] = '\0';
            nsegs++;
        }
    }

    int o = 0;
    if (abs) out[o++] = '/';
    for (int i = 0; i < nsegs; i++) {
        if (i > 0 && o + 1 < max_len) out[o++] = '/';
        for (int k = 0; segs[i][k] && o + 1 < max_len; k++) out[o++] = segs[i][k];
    }
    if (o == 0) out[o++] = '.';
    out[o] = '\0';
    return o;
}

void unix_format_mode(uint32_t mode, char out[11]) {
    uint32_t ft = mode & U_S_IFMT;
    out[0] = (ft == U_S_IFDIR) ? 'd' : (ft == U_S_IFCHR) ? 'c' : (ft == U_S_IFIFO) ? 'p' : '-';
    out[1] = (mode & 0400u) ? 'r' : '-';
    out[2] = (mode & 0200u) ? 'w' : '-';
    out[3] = (mode & 0100u) ? 'x' : '-';
    out[4] = (mode & 0040u) ? 'r' : '-';
    out[5] = (mode & 0020u) ? 'w' : '-';
    out[6] = (mode & 0010u) ? 'x' : '-';
    out[7] = (mode & 0004u) ? 'r' : '-';
    out[8] = (mode & 0002u) ? 'w' : '-';
    out[9] = (mode & 0001u) ? 'x' : '-';
    out[10] = '\0';
}

uint32_t unix_apply_umask(uint32_t mode, uint32_t umask_val) {
    return mode & ~(umask_val & 0777u);
}
