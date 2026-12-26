#include "core/apic64.h"
#include <string.h>

void apic64_init(apic64_state_t *a, uint32_t lapic_id, uint64_t bus_hz) {
    if (!a) return;
    memset(a, 0, sizeof(*a));
    a->lapic_id = lapic_id;
    a->bus_hz = bus_hz ? bus_hz : 100000000ULL;
    a->timer_div = 16;
}

void apic64_enable(apic64_state_t *a, uint8_t spurious_vec) {
    if (!a) return;
    a->svr = 0x100u | (uint32_t)spurious_vec;
}

int apic64_config_timer(apic64_state_t *a, uint8_t vec, uint32_t hz, uint32_t div, int periodic) {
    if (!a || hz == 0 || div == 0) return -1;
    uint64_t ticks = (a->bus_hz / div) / hz;
    if (ticks == 0) ticks = 1;
    if (ticks > 0xFFFFFFFFULL) ticks = 0xFFFFFFFFULL;
    a->timer_vec = vec;
    a->timer_div = div;
    a->timer_init = (uint32_t)ticks;
    a->timer_periodic = periodic ? 1u : 0u;
    return 0;
}

uint64_t apic64_build_ipi(apic64_state_t *a, uint32_t dest_id, uint8_t vec, uint8_t delivery_mode) {
    if (!a) return 0;
    uint32_t hi = (dest_id & 0xFFu) << 24;
    uint32_t lo = (uint32_t)vec | (((uint32_t)delivery_mode & 0x7u) << 8) | (1u << 14);
    a->last_icr_hi = hi;
    a->last_icr_lo = lo;
    a->ipi_sent++;
    return ((uint64_t)hi << 32) | (uint64_t)lo;
}

void apic64_eoi(apic64_state_t *a) {
    if (!a) return;
    a->eoi_count++;
}
