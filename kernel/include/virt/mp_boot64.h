#ifndef PROOS_VIRT_MP_BOOT64_H
#define PROOS_VIRT_MP_BOOT64_H
#include <stdint.h>
#include <stddef.h>
#define MP_MAX_CPUS 64
typedef enum { CPU_OFFLINE = 0, CPU_BOOTING = 1, CPU_ONLINE = 2 } cpu_state_t;
typedef struct {
    uint32_t    apic_id;
    cpu_state_t state;
    uint64_t    stack_top;
} mp_cpu_t;
typedef struct {
    mp_cpu_t cpus[MP_MAX_CPUS];
    size_t   count;
} mp_table64_t;
void   mp_boot64_init(mp_table64_t *t, uint32_t bsp_apic_id);
int    mp_boot64_register(mp_table64_t *t, uint32_t apic_id, uint64_t stack_top);
int    mp_boot64_mark_online(mp_table64_t *t, uint32_t apic_id);
size_t mp_boot64_online_count(const mp_table64_t *t);
#endif
