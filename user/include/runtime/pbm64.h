#ifndef PROOS_RT_PBM64_H
#define PROOS_RT_PBM64_H

#include <stdint.h>

typedef struct { uint64_t bits; } pbm64_t;

void pbm64_set(pbm64_t *b, int idx);
void pbm64_clr(pbm64_t *b, int idx);
int  pbm64_test(const pbm64_t *b, int idx);
int  pbm64_popcnt(const pbm64_t *b);
int  pbm64_ffz(const pbm64_t *b);

#endif
