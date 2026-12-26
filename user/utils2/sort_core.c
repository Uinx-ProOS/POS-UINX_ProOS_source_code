#include "utils2/sort_core.h"
#include <stdlib.h>
#include <string.h>

static int cmp_one(const char *a, const char *b, int numeric, int reverse) {
    int r;
    if (numeric) {
        long va = strtol(a, NULL, 10);
        long vb = strtol(b, NULL, 10);
        r = (va < vb) ? -1 : (va > vb ? 1 : 0);
    } else {
        r = strcmp(a, b);
    }
    return reverse ? -r : r;
}

void sort_lines(const char **lines, int count, int numeric, int reverse) {
    if (!lines || count <= 1) return;
    for (int i = 1; i < count; i++) {
        const char *key = lines[i];
        int j = i - 1;
        while (j >= 0 && cmp_one(lines[j], key, numeric, reverse) > 0) {
            lines[j + 1] = lines[j];
            j--;
        }
        lines[j + 1] = key;
    }
}
