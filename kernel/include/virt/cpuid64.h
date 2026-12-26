#ifndef PROOS_VIRT_CPUID64_H
#define PROOS_VIRT_CPUID64_H
#include <stdint.h>
typedef struct {
    uint32_t eax, ebx, ecx, edx;
} cpuid_regs_t;
typedef struct {
    char vendor[13];
    uint32_t max_basic;
    uint32_t has_sse2;
    uint32_t has_avx;
    uint32_t has_apic;
    uint32_t has_nx;
    uint32_t has_lm;
    uint32_t has_smep;
    uint32_t has_smap;
} cpu_features64_t;
void cpuid64_decode_vendor(const cpuid_regs_t *r0, char vendor[13]);
void cpuid64_decode_features(cpu_features64_t *f, const cpuid_regs_t *r1,
                             const cpuid_regs_t *r7, const cpuid_regs_t *ext1);
#endif
