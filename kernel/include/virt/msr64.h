#ifndef PROOS_VIRT_MSR64_H
#define PROOS_VIRT_MSR64_H
#include <stdint.h>
#define MSR_APIC_BASE  0x0000001BU
#define MSR_EFER       0xC0000080U
#define MSR_STAR       0xC0000081U
#define MSR_LSTAR      0xC0000082U
#define MSR_SFMASK     0xC0000084U
#define MSR_FS_BASE    0xC0000100U
#define EFER_SCE       (1ULL << 0)
#define EFER_LME       (1ULL << 8)
#define EFER_NXE       (1ULL << 11)
uint64_t msr64_pack_star(uint16_t kern_cs, uint16_t user_cs_base);
uint64_t msr64_enable_efer_flags(uint64_t cur, uint64_t flags);
int      msr64_is_valid_apic_base(uint64_t val);
#endif
