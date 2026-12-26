#ifndef PROOS_VIRT_TSC64_H
#define PROOS_VIRT_TSC64_H
#include <stdint.h>
typedef struct {
    uint64_t freq_hz;
    uint64_t boot_tsc;
} tsc64_t;
void     tsc64_init(tsc64_t *t, uint64_t freq_hz, uint64_t boot_tsc);
uint64_t tsc64_to_ns(const tsc64_t *t, uint64_t cur_tsc);
#endif
