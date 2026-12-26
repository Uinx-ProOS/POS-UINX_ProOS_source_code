#ifndef PROOS_POSIX_RLIMIT64_H
#define PROOS_POSIX_RLIMIT64_H
#include <stdint.h>
typedef enum { RLIMIT_NOFILE = 0, RLIMIT_AS = 1, RLIMIT_STACK = 2, RLIMIT_NPROC = 3, RLIMIT_COUNT = 4 } prlimit_id_t;
typedef struct {
    uint64_t rlim_cur;
    uint64_t rlim_max;
} prlimit64_t;
void rlimit64_init_defaults(prlimit64_t tbl[RLIMIT_COUNT]);
int  rlimit64_set(prlimit64_t tbl[RLIMIT_COUNT], prlimit_id_t id, uint64_t cur, uint64_t max, int is_root);
#endif
