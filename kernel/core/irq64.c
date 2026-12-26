#include "core/irq64.h"
#include <string.h>

void irq64_init(irq64_ctrl_t *c, uint8_t pic1_off, uint8_t pic2_off) {
    if (!c) return;
    memset(c, 0, sizeof(*c));
    c->mask = 0xFFFFu;
    c->pic1_offset = pic1_off;
    c->pic2_offset = pic2_off;
}

void irq64_mask(irq64_ctrl_t *c, uint8_t irq) {
    if (!c || irq >= IRQ64_COUNT) return;
    c->mask |= (uint16_t)(1u << irq);
}

void irq64_unmask(irq64_ctrl_t *c, uint8_t irq) {
    if (!c || irq >= IRQ64_COUNT) return;
    c->mask &= (uint16_t)~(1u << irq);
}

int irq64_is_masked(const irq64_ctrl_t *c, uint8_t irq) {
    if (!c || irq >= IRQ64_COUNT) return 1;
    return (c->mask & (uint16_t)(1u << irq)) != 0;
}

int irq64_register(irq64_ctrl_t *c, uint8_t irq, irq64_fn_t fn, void *ctx) {
    if (!c || irq >= IRQ64_COUNT) return -1;
    c->handlers[irq] = fn;
    c->ctxs[irq] = ctx;
    return 0;
}

int irq64_handle(irq64_ctrl_t *c, uint8_t irq) {
    if (!c || irq >= IRQ64_COUNT) return -1;
    if (irq64_is_masked(c, irq)) return 0;
    c->fires[irq]++;
    if (c->handlers[irq]) c->handlers[irq](irq, c->ctxs[irq]);
    c->eoi_count++;
    return 1;
}

uint8_t irq64_to_vector(const irq64_ctrl_t *c, uint8_t irq) {
    if (!c || irq >= IRQ64_COUNT) return 0;
    return (irq < 8) ? (uint8_t)(c->pic1_offset + irq) : (uint8_t)(c->pic2_offset + (irq - 8));
}
