#ifndef PROOS_CORE_APIC64_H
#define PROOS_CORE_APIC64_H

#include <stdint.h>

#define APIC_REG_ID      0x020u
#define APIC_REG_VER     0x030u
#define APIC_REG_TPR     0x080u
#define APIC_REG_EOI     0x0B0u
#define APIC_REG_SVR     0x0F0u
#define APIC_REG_ICR_LO  0x300u
#define APIC_REG_ICR_HI  0x310u
#define APIC_REG_LVT_TMR 0x320u
#define APIC_REG_TMR_IC  0x380u
#define APIC_REG_TMR_DIV 0x3E0u

typedef struct {
    uint32_t lapic_id;
    uint32_t svr;
    uint32_t timer_init;
    uint32_t timer_div;
    uint32_t timer_vec;
    uint8_t  timer_periodic;
    uint64_t bus_hz;
    uint64_t ipi_sent;
    uint64_t last_icr_lo;
    uint32_t last_icr_hi;
    uint64_t eoi_count;
} apic64_state_t;

void     apic64_init(apic64_state_t *a, uint32_t lapic_id, uint64_t bus_hz);
void     apic64_enable(apic64_state_t *a, uint8_t spurious_vec);
int      apic64_config_timer(apic64_state_t *a, uint8_t vec, uint32_t hz, uint32_t div, int periodic);
uint64_t apic64_build_ipi(apic64_state_t *a, uint32_t dest_id, uint8_t vec, uint8_t delivery_mode);
void     apic64_eoi(apic64_state_t *a);

#endif
