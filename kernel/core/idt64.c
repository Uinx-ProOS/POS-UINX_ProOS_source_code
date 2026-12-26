#include "core/idt64.h"
#include <string.h>

void idt64_init(idt64_table_t *t) {
    if (!t) return;
    memset(t, 0, sizeof(*t));
}

void idt64_set_gate(idt64_table_t *t, uint8_t vec, uint64_t isr_addr, uint16_t sel, uint8_t type_attr, uint8_t ist) {
    if (!t) return;
    idt64_entry_t *e = &t->entries[vec];
    e->offset_low  = (uint16_t)(isr_addr & 0xFFFFu);
    e->selector    = sel;
    e->ist         = (uint8_t)(ist & 0x07u);
    e->type_attr   = type_attr;
    e->offset_mid  = (uint16_t)((isr_addr >> 16) & 0xFFFFu);
    e->offset_high = (uint32_t)(isr_addr >> 32);
    e->zero        = 0;
}

uint64_t idt64_get_gate_addr(const idt64_table_t *t, uint8_t vec) {
    if (!t) return 0;
    const idt64_entry_t *e = &t->entries[vec];
    return (uint64_t)e->offset_low |
           ((uint64_t)e->offset_mid << 16) |
           ((uint64_t)e->offset_high << 32);
}

void idt64_register_handler(idt64_table_t *t, uint8_t vec, idt64_handler_t fn) {
    if (!t) return;
    t->handlers[vec] = fn;
}

int idt64_dispatch(idt64_table_t *t, uint8_t vec, uint64_t err, void *ctx) {
    if (!t) return -1;
    t->counts[vec]++;
    if (!t->handlers[vec]) return 0;
    t->handlers[vec](vec, err, ctx);
    return 1;
}
