#include "../include/kernel64.h"
#include "../include/io64.h"

static volatile uint64_t g_ticks = 0;

void pic64_remap(void) {
    outb(0x20, 0x11); io_wait();
    outb(0xA0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xA1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xA1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xA1, 0x01); io_wait();
    outb(0x21, 0xFE);
    outb(0xA1, 0xFF);
}

void pit64_init(uint32_t freq_hz) {
    if (freq_hz == 0) freq_hz = 100;
    uint32_t div = 1193182u / freq_hz;
    outb(0x43, 0x36);
    outb(0x40, (uint8_t)(div & 0xFFu));
    outb(0x40, (uint8_t)((div >> 8) & 0xFFu));
}

uint64_t pit64_ticks(void) { return g_ticks; }
