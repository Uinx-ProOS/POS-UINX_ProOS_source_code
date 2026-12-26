#ifndef _PROEL_KERNEL64_H
#define _PROEL_KERNEL64_H
#include <stdint.h>

#define PROEL_VERSION "0.2.0-x64"
#define PROEL_ARCH    64

void vga64_clear(void);
void vga64_set_attr(uint8_t attr);
void vga64_puts(const char *s);
void vga64_put_hex(uint64_t v);
void vga64_put_dec(uint64_t v);

void serial64_init(void);
void serial64_putc(char c);
void serial64_puts(const char *s);
void serial64_put_hex(uint64_t v);

void gdt64_init(void);
void idt64_init(void);
void pic64_remap(void);
void pit64_init(uint32_t freq_hz);
uint64_t pit64_ticks(void);

void pmm64_init(uint64_t mem_bytes, uint64_t kernel_end);
uint64_t pmm64_alloc_frame(void);
void pmm64_free_frame(uint64_t addr);
uint64_t pmm64_free_count(void);
uint64_t pmm64_total_count(void);

void syscall64_init(void);
int64_t syscall64_dispatch(uint64_t num, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6);

void kmain64(uint64_t mb_magic, uint64_t mb_info);

#endif
