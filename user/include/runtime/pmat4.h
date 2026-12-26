#ifndef PROOS_RT_PMAT4_H
#define PROOS_RT_PMAT4_H

typedef struct { double m[16]; } pmat4_t;

void pmat4_identity(pmat4_t *out);
void pmat4_mul(pmat4_t *out, const pmat4_t *a, const pmat4_t *b);
void pmat4_transpose(pmat4_t *out, const pmat4_t *a);

#endif
