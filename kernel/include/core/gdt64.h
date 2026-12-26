#ifndef PROOS_CORE_GDT64_H
#define PROOS_CORE_GDT64_H

#include <stdint.h>

#define GDT64_NULL_SEL   0x00u
#define GDT64_KCODE_SEL  0x08u
#define GDT64_KDATA_SEL  0x10u
#define GDT64_UDATA_SEL  0x18u
#define GDT64_UCODE_SEL  0x20u
#define GDT64_TSS_SEL    0x28u
#define GDT64_MAX_ENTRIES 8

typedef struct __attribute__((packed)) {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  gran;
    uint8_t  base_high;
} gdt64_entry_t;

typedef struct __attribute__((packed)) {
    uint16_t length;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  flags1;
    uint8_t  flags2;
    uint8_t  base_high;
    uint32_t base_upper;
    uint32_t reserved;
} gdt64_tss_entry_t;

typedef struct __attribute__((packed)) {
    uint32_t reserved0;
    uint64_t rsp[3];
    uint64_t reserved1;
    uint64_t ist[7];
    uint64_t reserved2;
    uint16_t reserved3;
    uint16_t iopb_offset;
} tss64_t;

typedef struct __attribute__((packed)) {
    uint16_t limit;
    uint64_t base;
} gdt64_ptr_t;

typedef struct {
    gdt64_entry_t entries[GDT64_MAX_ENTRIES];
    tss64_t       tss;
    gdt64_ptr_t   ptr;
    int           used;
} gdt64_table_t;

void gdt64_init(gdt64_table_t *g, uint64_t kernel_rsp0);
void gdt64_set_gate(gdt64_table_t *g, int idx, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran);
void gdt64_set_tss(gdt64_table_t *g, int idx, uint64_t base, uint32_t limit);
void gdt64_set_ist(gdt64_table_t *g, int ist_idx, uint64_t stack_top);
uint64_t gdt64_entry_base(const gdt64_entry_t *e);
uint8_t  gdt64_entry_dpl(const gdt64_entry_t *e);

#endif
