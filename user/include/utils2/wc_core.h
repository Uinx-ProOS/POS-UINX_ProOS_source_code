#ifndef PROOS_UTILS2_WC_CORE_H
#define PROOS_UTILS2_WC_CORE_H

#include <stddef.h>

typedef struct {
    size_t lines;
    size_t words;
    size_t bytes;
    size_t max_line_len;
} wc_stats_t;

void wc_count(const char *text, size_t len, wc_stats_t *out);

#endif
