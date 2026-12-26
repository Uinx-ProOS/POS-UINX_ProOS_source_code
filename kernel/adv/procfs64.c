#include "adv/procfs64.h"
#include <stdio.h>

int procfs64_meminfo(const procfs64_snapshot_t *sn, char *out, size_t out_sz) {
    if (!sn || !out || out_sz == 0) return -1;
    uint64_t avail = sn->free_kb;
    return snprintf(out, out_sz,
        "MemTotal: %llu kB\nMemFree: %llu kB\nMemAvailable: %llu kB\n",
        (unsigned long long)sn->total_kb,
        (unsigned long long)sn->free_kb,
        (unsigned long long)avail);
}

int procfs64_uptime(const procfs64_snapshot_t *sn, char *out, size_t out_sz) {
    if (!sn || !out || out_sz == 0) return -1;
    return snprintf(out, out_sz, "%llu.00 %llu.00\n",
        (unsigned long long)sn->uptime_s,
        (unsigned long long)(sn->uptime_s * sn->ncpus));
}

int procfs64_version(char *out, size_t out_sz) {
    if (!out || out_sz == 0) return -1;
    return snprintf(out, out_sz, "ProOS 0.21.0-x64 (pcc native, GPL-3.0-or-later)\n");
}
