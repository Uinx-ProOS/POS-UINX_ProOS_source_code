#include "posix/time_spec64.h"

ptimespec64_t ptimespec_norm(ptimespec64_t t) {
    const int64_t NS = 1000000000LL;
    while (t.tv_nsec >= NS) { t.tv_sec++; t.tv_nsec -= NS; }
    while (t.tv_nsec < 0)   { t.tv_sec--; t.tv_nsec += NS; }
    return t;
}

ptimespec64_t ptimespec_add(ptimespec64_t a, ptimespec64_t b) {
    ptimespec64_t r = { a.tv_sec + b.tv_sec, a.tv_nsec + b.tv_nsec };
    return ptimespec_norm(r);
}

int ptimespec_cmp(ptimespec64_t a, ptimespec64_t b) {
    a = ptimespec_norm(a); b = ptimespec_norm(b);
    if (a.tv_sec != b.tv_sec) return a.tv_sec < b.tv_sec ? -1 : 1;
    if (a.tv_nsec != b.tv_nsec) return a.tv_nsec < b.tv_nsec ? -1 : 1;
    return 0;
}
