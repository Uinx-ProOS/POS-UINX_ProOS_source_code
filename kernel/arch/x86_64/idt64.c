#include "../../include/kernel64.h"

struct __attribute__((packed)) IdtEntry64 {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  ist;
    uint8_t  type_attr;
    uint16_t offset_mid;
    uint32_t offset_high;
    uint32_t zero;
};

struct __attribute__((packed)) IdtPtr64 {
    uint16_t limit;
    uint64_t base;
};

static struct IdtEntry64 idt64[256];
static struct IdtPtr64 idtr64;

static void idt64_default_handler(void) {
    vga64_puts("[Proel x64] unhandled exception/IRQ — halting.\n");
    serial64_puts("[Proel x64] unhandled exception/IRQ\n");
    for (;;) __asm__ volatile("cli; hlt");
}

static void idt64_set_gate(int vec, uint64_t handler, uint8_t attr) {
    idt64[vec].offset_low  = (uint16_t)(handler & 0xFFFFu);
    idt64[vec].selector    = 0x08;
    idt64[vec].ist         = 0;
    idt64[vec].type_attr   = attr;
    idt64[vec].offset_mid  = (uint16_t)((handler >> 16) & 0xFFFFu);
    idt64[vec].offset_high = (uint32_t)(handler >> 32);
    idt64[vec].zero        = 0;
}

void idt64_init(void) {
    uint64_t def = (uint64_t)(uintptr_t)idt64_default_handler;
    for (int i = 0; i < 256; i++) idt64_set_gate(i, def, 0x8E);
    idtr64.limit = sizeof(idt64) - 1;
    idtr64.base  = (uint64_t)(uintptr_t)idt64;

#if defined(__x86_64__) || defined(__i386__) /* FIX4_ARCH_GUARD */
    __asm__ volatile("lidt %0" : : "m"(idtr64));
#endif

}
