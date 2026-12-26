#ifndef PROOS_CORE_IRQ64_H
#define PROOS_CORE_IRQ64_H

#include <stdint.h>

#define IRQ64_COUNT 16
#define IRQ64_PIC1_BASE 0x20u
#define IRQ64_PIC2_BASE 0x28u

typedef void (*irq64_fn_t)(uint8_t irq, void *ctx);

typedef struct {
    uint16_t   mask;
    uint8_t    pic1_offset;
    uint8_t    pic2_offset;
    irq64_fn_t handlers[IRQ64_COUNT];
    void      *ctxs[IRQ64_COUNT];
    uint64_t   fires[IRQ64_COUNT];
    uint64_t   eoi_count;
} irq64_ctrl_t;

void irq64_init(irq64_ctrl_t *c, uint8_t pic1_off, uint8_t pic2_off);
void irq64_mask(irq64_ctrl_t *c, uint8_t irq);
void irq64_unmask(irq64_ctrl_t *c, uint8_t irq);
int  irq64_is_masked(const irq64_ctrl_t *c, uint8_t irq);
int  irq64_register(irq64_ctrl_t *c, uint8_t irq, irq64_fn_t fn, void *ctx);
int  irq64_handle(irq64_ctrl_t *c, uint8_t irq);
uint8_t irq64_to_vector(const irq64_ctrl_t *c, uint8_t irq);

#endif
