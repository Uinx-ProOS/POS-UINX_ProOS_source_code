#ifndef PROOS_RT_PSTATS_H
#define PROOS_RT_PSTATS_H

#include <stdint.h>

typedef struct {
    uint64_t n;
    double   mean;
    double   m2;
    double   min_v;
    double   max_v;
} pstats_t;

void   pstats_init(pstats_t *s);
void   pstats_push(pstats_t *s, double x);
double pstats_variance(const pstats_t *s);

#endif
