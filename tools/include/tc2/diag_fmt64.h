#ifndef PROOS_TC2_DIAG_FMT64_H
#define PROOS_TC2_DIAG_FMT64_H
#include <stdint.h>
#include <stddef.h>
typedef enum { DIAG_NOTE, DIAG_WARN, DIAG_ERROR } diag_sev_t;
typedef struct {
    uint32_t notes;
    uint32_t warnings;
    uint32_t errors;
} diag_counts_t;
int diag_fmt64_line(char *out, size_t out_sz, diag_counts_t *cnt,
                    diag_sev_t sev, const char *file, uint32_t line, uint32_t col,
                    const char *msg);
#endif
