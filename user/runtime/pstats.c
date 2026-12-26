#include "runtime/pstats.h"

void pstats_init(pstats_t *s) {
    if (!s) return;
    s->n = 0; s->mean = 0.0; s->m2 = 0.0; s->min_v = 0.0; s->max_v = 0.0;
}

void pstats_push(pstats_t *s, double x) {
    if (!s) return;
    s->n++;
    if (s->n == 1) { s->min_v = s->max_v = x; }
    else { if (x < s->min_v) s->min_v = x; if (x > s->max_v) s->max_v = x; }
    double delta = x - s->mean;
    s->mean += delta / (double)s->n;
    double delta2 = x - s->mean;
    s->m2 += delta * delta2;
}

double pstats_variance(const pstats_t *s) {
    if (!s || s->n < 2) return 0.0;
    return s->m2 / (double)(s->n - 1);
}
