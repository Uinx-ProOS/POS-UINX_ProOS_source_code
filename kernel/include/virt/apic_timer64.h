#ifndef PROOS_VIRT_APIC_TIMER64_H
#define PROOS_VIRT_APIC_TIMER64_H
#include <stdint.h>
uint32_t apic_timer64_calc_init(uint64_t bus_hz, uint32_t div, uint32_t target_hz);
#endif
