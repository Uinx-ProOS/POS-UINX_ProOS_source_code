#include "../../include/kernel.h"
struct __attribute__((packed)) idt_entry {
    uint16_t base_low, sel;
    uint8_t  always0, flags;
    uint16_t base_high;
};
struct __attribute__((packed)) idt_ptr { uint16_t limit; uint32_t base; };

static struct idt_entry idt[256];
static struct idt_ptr idtp;
extern void idt_load(uint32_t);
extern void irq0_stub(void);

static void set_gate(uint8_t n, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[n].base_low = base & 0xFFFF;
    idt[n].base_high = (base >> 16) & 0xFFFF;
    idt[n].sel = sel;
    idt[n].always0 = 0;
    idt[n].flags = flags;
}
void idt_init(void) {
    idtp.limit = sizeof(idt) - 1;
    idtp.base = (uint32_t)&idt;
    for (int i = 0; i < 256; i++) set_gate((uint8_t)i, 0, 0, 0);
    set_gate(32, (uint32_t)irq0_stub, 0x08, 0x8E);
    idt_load((uint32_t)&idtp);
}
