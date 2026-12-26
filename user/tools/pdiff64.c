#include "tools/pdiff64.h"

size_t pdiff64_byte_diffs(const uint8_t *a, size_t alen, const uint8_t *b, size_t blen) {
    size_t minl = alen < blen ? alen : blen;
    size_t maxl = alen > blen ? alen : blen;
    size_t diffs = maxl - minl;
    for (size_t i = 0; i < minl; i++) if (a[i] != b[i]) diffs++;
    return diffs;
}
