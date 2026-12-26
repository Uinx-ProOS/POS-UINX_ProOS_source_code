#ifndef PROOS_SYSD_CRON64_H
#define PROOS_SYSD_CRON64_H

#include <stdint.h>

typedef struct {
    int min;  /* -1 = any */
    int hour; /* -1 = any */
    int dom;  /* -1 = any */
    int mon;  /* -1 = any */
    int dow;  /* -1 = any */
} cron64_spec_t;

int cron64_parse(const char *expr, cron64_spec_t *out);
int cron64_match(const cron64_spec_t *sp, int min, int hour, int dom, int mon, int dow);

#endif
