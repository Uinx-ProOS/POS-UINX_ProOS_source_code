#include "virt/fpu_sse64.h"
#include <string.h>

void fpu_sse64_init_state(fpu_state64_t *s) {
    memset(s, 0, sizeof(*s));
    s->mxcsr = 0x1F80U; /* Default IEEE-754 masked exceptions */
    s->initialized = 1;
}

int fpu_sse64_validate_mxcsr(uint32_t mxcsr) {
    return (mxcsr & 0xFFFF0000U) == 0U;
}
