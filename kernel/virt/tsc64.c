#include "virt/tsc64.h"

void tsc64_init(tsc64_t *t, uint64_t freq_hz, uint64_t boot_tsc) {
    t->freq_hz = freq_hz ? freq_hz : 1000000000ULL;
    t->boot_tsc = boot_tsc;
}

uint64_t tsc64_to_ns(const tsc64_t *t, uint64_t cur_tsc) {
    uint64_t delta = (cur_tsc >= t->boot_tsc) ? (cur_tsc - t->boot_tsc) : 0ULL;
    return (delta * 1000000000ULL) / t->freq_hz;
}
