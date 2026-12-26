#include "virt/cpuid64.h"
#include <string.h>

void cpuid64_decode_vendor(const cpuid_regs_t *r0, char vendor[13]) {
    memcpy(vendor + 0, &r0->ebx, 4);
    memcpy(vendor + 4, &r0->edx, 4);
    memcpy(vendor + 8, &r0->ecx, 4);
    vendor[12] = '\0';
}

void cpuid64_decode_features(cpu_features64_t *f, const cpuid_regs_t *r1,
                             const cpuid_regs_t *r7, const cpuid_regs_t *ext1) {
    f->has_sse2 = (r1->edx >> 26) & 1U;
    f->has_apic = (r1->edx >> 9) & 1U;
    f->has_avx  = (r1->ecx >> 28) & 1U;
    f->has_smep = (r7->ebx >> 7) & 1U;
    f->has_smap = (r7->ebx >> 20) & 1U;
    f->has_nx   = (ext1->edx >> 20) & 1U;
    f->has_lm   = (ext1->edx >> 29) & 1U;
}
