#ifndef PROOS_CORE_IDT64_H
#define PROOS_CORE_IDT64_H

#include <stdint.h>

#define IDT64_VECTORS 256
#define IDT64_GATE_INT  0x8Eu
#define IDT64_GATE_TRAP 0x8Fu
#define IDT64_GATE_USER 0xEEu

typedef struct __attribute__((packed)) {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  ist;
    uint8_t  type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
} idt64_entry_t;

typedef void (*idt64_handler_t)(uint8_t vector, uint64_t error_code, void *ctx);

typedef struct {
    idt64_entry_t   entries[IDT64_VECTORS];
    idt64_handler_t handlers[IDT64_VECTORS];
    uint64_t        counts[IDT64_VECTORS];
} idt64_table_t;

void     idt64_init(idt64_table_t *t);
void     idt64_set_gate(idt64_table_t *t, uint8_t vec, uint64_t isr_addr, uint16_t sel, uint8_t type_attr, uint8_t ist);
uint64_t idt64_get_gate_addr(const idt64_table_t *t, uint8_t vec);
void     idt64_register_handler(idt64_table_t *t, uint8_t vec, idt64_handler_t fn);
int      idt64_dispatch(idt64_table_t *t, uint8_t vec, uint64_t err, void *ctx);

#endif
