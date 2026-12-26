#include "virt/mp_boot64.h"
#include <string.h>

void mp_boot64_init(mp_table64_t *t, uint32_t bsp_apic_id) {
    memset(t, 0, sizeof(*t));
    t->cpus[0].apic_id = bsp_apic_id;
    t->cpus[0].state = CPU_ONLINE;
    t->count = 1;
}

int mp_boot64_register(mp_table64_t *t, uint32_t apic_id, uint64_t stack_top) {
    if (!t || t->count >= MP_MAX_CPUS) return -1;
    t->cpus[t->count].apic_id = apic_id;
    t->cpus[t->count].state = CPU_BOOTING;
    t->cpus[t->count].stack_top = stack_top;
    t->count++;
    return 0;
}

int mp_boot64_mark_online(mp_table64_t *t, uint32_t apic_id) {
    for (size_t i = 0; i < t->count; i++) {
        if (t->cpus[i].apic_id == apic_id) {
            t->cpus[i].state = CPU_ONLINE;
            return 0;
        }
    }
    return -1;
}

size_t mp_boot64_online_count(const mp_table64_t *t) {
    size_t n = 0;
    for (size_t i = 0; i < t->count; i++) if (t->cpus[i].state == CPU_ONLINE) n++;
    return n;
}
