#include "virt/apic_timer64.h"

uint32_t apic_timer64_calc_init(uint64_t bus_hz, uint32_t div, uint32_t target_hz) {
    if (div == 0 || target_hz == 0) return 0;
    uint64_t val = (bus_hz / div) / target_hz;
    if (val > 0xFFFFFFFFULL) val = 0xFFFFFFFFULL;
    return (uint32_t)val;
}
