#include "posix/rlimit64.h"

void rlimit64_init_defaults(prlimit64_t tbl[RLIMIT_COUNT]) {
    tbl[RLIMIT_NOFILE].rlim_cur = 1024;             tbl[RLIMIT_NOFILE].rlim_max = 4096;
    tbl[RLIMIT_AS].rlim_cur     = 512ULL * 1048576; tbl[RLIMIT_AS].rlim_max     = 2048ULL * 1048576;
    tbl[RLIMIT_STACK].rlim_cur  = 8ULL * 1048576;   tbl[RLIMIT_STACK].rlim_max  = 64ULL * 1048576;
    tbl[RLIMIT_NPROC].rlim_cur  = 256;              tbl[RLIMIT_NPROC].rlim_max  = 1024;
}

int rlimit64_set(prlimit64_t tbl[RLIMIT_COUNT], prlimit_id_t id, uint64_t cur, uint64_t max, int is_root) {
    if ((int)id < 0 || id >= RLIMIT_COUNT || cur > max) return -1;
    if (!is_root && max > tbl[id].rlim_max) return -2;
    tbl[id].rlim_cur = cur;
    tbl[id].rlim_max = max;
    return 0;
}
