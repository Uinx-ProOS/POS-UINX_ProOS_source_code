#include "sysd/cron64.h"
#include <stdlib.h>

static int parse_field(const char **pp, int *out) {
    const char *p = *pp;
    while (*p == ' ' || *p == '\t') p++;
    if (*p == '*') { *out = -1; p++; *pp = p; return 0; }
    char *end = NULL;
    long v = strtol(p, &end, 10);
    if (end == p) return -1;
    *out = (int)v;
    *pp = end;
    return 0;
}

int cron64_parse(const char *expr, cron64_spec_t *out) {
    if (!expr || !out) return -1;
    const char *p = expr;
    if (parse_field(&p, &out->min) || parse_field(&p, &out->hour) ||
        parse_field(&p, &out->dom) || parse_field(&p, &out->mon) ||
        parse_field(&p, &out->dow)) return -1;
    return 0;
}

int cron64_match(const cron64_spec_t *sp, int min, int hour, int dom, int mon, int dow) {
    if (!sp) return 0;
    if (sp->min >= 0 && sp->min != min) return 0;
    if (sp->hour >= 0 && sp->hour != hour) return 0;
    if (sp->dom >= 0 && sp->dom != dom) return 0;
    if (sp->mon >= 0 && sp->mon != mon) return 0;
    if (sp->dow >= 0 && sp->dow != dow) return 0;
    return 1;
}
