#include "../include/kernel.h"
#include "../include/io.h"

static volatile uint32_t ticks = 0;

void pic_remap(void) {
    outb(0x20, 0x11); outb(0xA0, 0x11);
    outb(0x21, 0x20); outb(0xA1, 0x28);
    outb(0x21, 0x04); outb(0xA1, 0x02);
    outb(0x21, 0x01); outb(0xA1, 0x01);
    outb(0x21, 0xFE); outb(0xA1, 0xFF); /* unmask IRQ0 only */
}
void pit_init(uint32_t freq_hz) {
    uint32_t div = 1193180 / freq_hz;
    outb(0x43, 0x36);
    outb(0x40, (uint8_t)(div & 0xFF));
    outb(0x40, (uint8_t)((div >> 8) & 0xFF));
}
void pit_handler(void) {
    ticks++;
    outb(0x20, 0x20);
}
uint32_t pit_ticks(void) { return ticks; }
