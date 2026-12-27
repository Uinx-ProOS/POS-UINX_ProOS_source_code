#include "../include/kernel.h"
extern uint32_t _kernel_end;

void kernel_main(uint32_t magic, uint32_t mboot_addr) {
    (void)mboot_addr;
    vga_clear();
    vga_puts("[proKernel] ProOS bare-metal kernel v0.1\n");
    vga_puts("[proKernel] Multiboot magic: "); vga_put_hex(magic); vga_puts("\n");
    gdt_init(); vga_puts("[proKernel] GDT initialized\n");
    pic_remap(); vga_puts("[proKernel] PIC remapped (IRQ0 unmasked)\n");
    idt_init(); vga_puts("[proKernel] IDT loaded\n");
    pit_init(100); vga_puts("[proKernel] PIT armed @ 100Hz\n");
    pmm_init(32768, (uint32_t)&_kernel_end);
    vga_puts("[proKernel] PMM free frames (4KB): "); vga_put_dec(pmm_free_count()); vga_puts("\n");
    vga_puts("[proKernel] Next stage: VMM + int 0x80 + PELF loader -> prinit (PID 1)\n");

#if defined(__x86_64__) || defined(__i386__) /* FIX4_ARCH_GUARD */
    __asm__ volatile("sti");
#endif

    for (;;)
#if defined(__x86_64__) || defined(__i386__) /* FIX4_ARCH_GUARD */
 __asm__ volatile("hlt");
#endif

}
