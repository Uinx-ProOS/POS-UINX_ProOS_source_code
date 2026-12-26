#include "tc2/diag_fmt64.h"
#include <stdio.h>

int diag_fmt64_line(char *out, size_t out_sz, diag_counts_t *cnt,
                    diag_sev_t sev, const char *file, uint32_t line, uint32_t col,
                    const char *msg) {
    const char *lbl = "note";
    if (sev == DIAG_WARN) { lbl = "warning"; if (cnt) cnt->warnings++; }
    else if (sev == DIAG_ERROR) { lbl = "error"; if (cnt) cnt->errors++; }
    else if (cnt) { cnt->notes++; }
    return snprintf(out, out_sz, "%s:%u:%u: %s: %s",
                    file ? file : "<unknown>", line, col, lbl, msg ? msg : "");
}
