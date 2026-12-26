#include "virt/msr64.h"

uint64_t msr64_pack_star(uint16_t kern_cs, uint16_t user_cs_base) {
    return ((uint64_t)user_cs_base << 48) | ((uint64_t)kern_cs << 32);
}

uint64_t msr64_enable_efer_flags(uint64_t cur, uint64_t flags) {
    return cur | (flags & (EFER_SCE | EFER_LME | EFER_NXE));
}

int msr64_is_valid_apic_base(uint64_t val) {
    uint64_t addr = val & 0x000FFFFFFFFFF000ULL;
    return addr != 0ULL && (val & (1ULL << 11)) != 0ULL;
}
