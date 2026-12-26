#include "runtime/pbm64.h"

void pbm64_set(pbm64_t *b, int idx) { if (b && idx >= 0 && idx < 64) b->bits |= (1ULL << idx); }
void pbm64_clr(pbm64_t *b, int idx) { if (b && idx >= 0 && idx < 64) b->bits &= ~(1ULL << idx); }
int  pbm64_test(const pbm64_t *b, int idx) { return (b && idx >= 0 && idx < 64) ? ((b->bits >> idx) & 1ULL) != 0 : 0; }

int pbm64_popcnt(const pbm64_t *b) {
    if (!b) return 0;
    uint64_t x = b->bits;
    int c = 0;
    while (x) { x &= (x - 1ULL); c++; }
    return c;
}

int pbm64_ffz(const pbm64_t *b) {
    if (!b) return -1;
    for (int i = 0; i < 64; i++) if (!((b->bits >> i) & 1ULL)) return i;
    return -1;
}
