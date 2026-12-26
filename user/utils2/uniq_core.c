#include "utils2/uniq_core.h"
#include <string.h>

int uniq_collapse(const char **in_lines, int in_count, const char **out_lines, int *out_counts, int max_out) {
    if (!in_lines || !out_lines || in_count <= 0 || max_out <= 0) return 0;
    int oc = 0;
    for (int i = 0; i < in_count; i++) {
        if (oc > 0 && strcmp(out_lines[oc - 1], in_lines[i]) == 0) {
            if (out_counts) out_counts[oc - 1]++;
        } else if (oc < max_out) {
            out_lines[oc] = in_lines[i];
            if (out_counts) out_counts[oc] = 1;
            oc++;
        }
    }
    return oc;
}
