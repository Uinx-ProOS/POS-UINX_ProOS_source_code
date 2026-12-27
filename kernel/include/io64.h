#ifndef _PROEL_IO64_H
#define _PROEL_IO64_H
#include <stdint.h>

#if defined(__x86_64__) || defined(__i386__)
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}
static inline void outw(uint16_t port, uint16_t val) {
    __asm__ volatile("outw %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint16_t inw(uint16_t port) {
    uint16_t ret;
    __asm__ volatile("inw %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}
static inline void outl(uint16_t port, uint32_t val) {
    __asm__ volatile("outl %0, %1" : : "a"(val), "Nd"(port));
}
static inline uint32_t inl(uint16_t port) {
    uint32_t ret;
    __asm__ volatile("inl %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}
static inline void io_wait(void) { outb(0x80, 0); }
static inline uint64_t rdmsr(uint32_t msr) {
    uint32_t lo, hi;
    __asm__ volatile("rdmsr" : "=a"(lo), "=d"(hi) : "c"(msr));
    return ((uint64_t)hi << 32) | lo;
}
static inline void wrmsr(uint32_t msr, uint64_t val) {
    uint32_t lo = (uint32_t)(val & 0xFFFFFFFFu);
    uint32_t hi = (uint32_t)(val >> 32);
    __asm__ volatile("wrmsr" : : "c"(msr), "a"(lo), "d"(hi));
}
static inline void invlpg(uint64_t addr) {
    __asm__ volatile("invlpg (%0)" : : "r"(addr) : "memory");
}
static inline uint64_t read_cr3(void) {
    uint64_t val;
    __asm__ volatile("mov %%cr3, %0" : "=r"(val));
    return val;
}
static inline void write_cr3(uint64_t val) {
    __asm__ volatile("mov %0, %%cr3" : : "r"(val) : "memory");
}
static inline void cpu_cli(void) { __asm__ volatile("cli"); }
static inline void cpu_sti(void) { __asm__ volatile("sti"); }
static inline void cpu_hlt(void) { __asm__ volatile("hlt"); }
#else
/* Host-side portability stubs (e.g., ARM64 Termux syntax/unit checks) */
static inline void     outb(uint16_t port, uint8_t val)   { (void)port; (void)val; }
static inline uint8_t  inb(uint16_t port)                 { (void)port; return 0; }
static inline void     outw(uint16_t port, uint16_t val)  { (void)port; (void)val; }
static inline uint16_t inw(uint16_t port)                 { (void)port; return 0; }
static inline void     outl(uint16_t port, uint32_t val)  { (void)port; (void)val; }
static inline uint32_t inl(uint16_t port)                 { (void)port; return 0; }
static inline void     io_wait(void)                      {}
static inline uint64_t rdmsr(uint32_t msr)                { (void)msr; return 0; }
static inline void     wrmsr(uint32_t msr, uint64_t val)  { (void)msr; (void)val; }
static inline void     invlpg(uint64_t addr)              { (void)addr; }
static inline uint64_t read_cr3(void)                     { return 0; }
static inline void     write_cr3(uint64_t val)            { (void)val; }
static inline void     cpu_cli(void)                      {}
static inline void     cpu_sti(void)                      {}
static inline void     cpu_hlt(void)                      {}
#endif

#endif
