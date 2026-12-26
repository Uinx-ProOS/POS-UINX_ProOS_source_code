#ifndef PROOS_POSIX_TIME_SPEC64_H
#define PROOS_POSIX_TIME_SPEC64_H
#include <stdint.h>
typedef struct {
    int64_t tv_sec;
    int64_t tv_nsec;
} ptimespec64_t;
ptimespec64_t ptimespec_norm(ptimespec64_t t);
ptimespec64_t ptimespec_add(ptimespec64_t a, ptimespec64_t b);
int           ptimespec_cmp(ptimespec64_t a, ptimespec64_t b);
#endif
