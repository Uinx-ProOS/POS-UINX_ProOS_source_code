#ifndef _KERNEL_H
#define _KERNEL_H
#include <stdint.h>

void vga_clear(void);
void vga_puts(const char *s);
void vga_put_hex(uint32_t v);
void vga_put_dec(uint32_t v);

void gdt_init(void);
void idt_init(void);
void pic_remap(void);
void pit_init(uint32_t freq_hz);
uint32_t pit_ticks(void);

void pmm_init(uint32_t mem_kb, uint32_t kernel_end);
uint32_t pmm_alloc_frame(void);
void pmm_free_frame(uint32_t addr);
uint32_t pmm_free_count(void);
#endif
