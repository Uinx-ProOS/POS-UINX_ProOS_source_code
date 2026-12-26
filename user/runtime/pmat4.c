#include "runtime/pmat4.h"
#include <string.h>

void pmat4_identity(pmat4_t *out) {
    memset(out, 0, sizeof(*out));
    out->m[0] = out->m[5] = out->m[10] = out->m[15] = 1.0;
}

void pmat4_mul(pmat4_t *out, const pmat4_t *a, const pmat4_t *b) {
    pmat4_t r;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            double s = 0.0;
            for (int k = 0; k < 4; k++) s += a->m[i * 4 + k] * b->m[k * 4 + j];
            r.m[i * 4 + j] = s;
        }
    }
    *out = r;
}

void pmat4_transpose(pmat4_t *out, const pmat4_t *a) {
    pmat4_t r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r.m[j * 4 + i] = a->m[i * 4 + j];
    *out = r;
}
