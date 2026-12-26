#ifndef PROOS_ADV_PROCFS64_H
#define PROOS_ADV_PROCFS64_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint64_t total_kb;
    uint64_t free_kb;
    uint64_t uptime_s;
    uint32_t procs_total;
    uint32_t procs_running;
    uint32_t ncpus;
} procfs64_snapshot_t;

int procfs64_meminfo(const procfs64_snapshot_t *sn, char *out, size_t out_sz);
int procfs64_uptime(const procfs64_snapshot_t *sn, char *out, size_t out_sz);
int procfs64_version(char *out, size_t out_sz);

#endif
