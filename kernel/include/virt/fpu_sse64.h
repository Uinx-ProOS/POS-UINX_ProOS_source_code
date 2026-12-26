#ifndef PROOS_VIRT_FPU_SSE64_H
#define PROOS_VIRT_FPU_SSE64_H
#include <stdint.h>
typedef struct {
    uint8_t fxsave_area[512];
    uint32_t mxcsr;
    int initialized;
} fpu_state64_t;
void fpu_sse64_init_state(fpu_state64_t *s);
int  fpu_sse64_validate_mxcsr(uint32_t mxcsr);
#endif
