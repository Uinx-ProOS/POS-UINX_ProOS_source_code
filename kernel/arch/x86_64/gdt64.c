/*
 * gdt64.c - 64-bit GDT + TSS64 with dynamic RSP0 update for Ring 3
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include "../../include/kernel64.h"
#include "../../include/ring3.h"

struct __attribute__((packed)) GdtEntry64 {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  gran;
    uint8_t  base_high;
};

struct __attribute__((packed)) TssDesc64 {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid1;
    uint8_t  access;
    uint8_t  gran;
    uint8_t  base_mid2;
    uint32_t base_high;
    uint32_t reserved;
};

struct __attribute__((packed)) Tss64 {
    uint32_t rsv0;
    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;
    uint64_t rsv1;
    uint64_t ist[7];
    uint64_t rsv2;
    uint16_t rsv3;
    uint16_t iopb;
};

struct __attribute__((packed)) GdtPtr64 {
    uint16_t limit;
    uint64_t base;
};

static struct GdtEntry64 gdt64[7];
static struct Tss64 tss64;
static struct GdtPtr64 gdtr64;

static void set_seg(int idx, uint8_t access, uint8_t gran) {
    gdt64[idx].limit_low = 0xFFFF;
    gdt64[idx].base_low  = 0;
    gdt64[idx].base_mid  = 0;
    gdt64[idx].access    = access;
    gdt64[idx].gran      = gran;
    gdt64[idx].base_high = 0;
}

static void set_tss(int idx, uint64_t base, uint32_t limit) {
    struct TssDesc64 *d = (struct TssDesc64 *)&gdt64[idx];
    d->limit_low = (uint16_t)(limit & 0xFFFFu);
    d->base_low  = (uint16_t)(base & 0xFFFFu);
    d->base_mid1 = (uint8_t)((base >> 16) & 0xFFu);
    d->access    = 0x89; /* Present, 64-bit TSS available */
    d->gran      = (uint8_t)((limit >> 16) & 0x0Fu);
    d->base_mid2 = (uint8_t)((base >> 24) & 0xFFu);
    d->base_high = (uint32_t)(base >> 32);
    d->reserved  = 0;
}

void gdt64_set_kernel_stack(uint64_t rsp0) {
    tss64.rsp0 = rsp0;
}

void ring3_launch_prinit(uint64_t user_rip, uint64_t user_stack_top, uint64_t kstack_top) {
    gdt64_set_kernel_stack(kstack_top);
    serial64_puts("[Proel] entering Ring 3 via iretq -> RIP=");
    serial64_put_hex(user_rip);
    serial64_puts(" RSP=");
    serial64_put_hex(user_stack_top);
    serial64_puts("\n");
    ring3_enter(user_rip, user_stack_top);
}

void gdt64_init(void) {
    set_seg(0, 0x00, 0x00); /* 0x00: Null */
    set_seg(1, 0x9A, 0x20); /* 0x08: Kernel Code 64 */
    set_seg(2, 0x92, 0x00); /* 0x10: Kernel Data 64 */
    set_seg(3, 0xFA, 0x20); /* 0x18: User Code 64 (Ring 3) */
    set_seg(4, 0xF2, 0x00); /* 0x20: User Data 64 (Ring 3) */

    for (uint64_t i = 0; i < sizeof(tss64); i++) ((uint8_t *)&tss64)[i] = 0;
    tss64.iopb = sizeof(tss64);
    set_tss(5, (uint64_t)(uintptr_t)&tss64, sizeof(tss64) - 1);

    gdtr64.limit = sizeof(gdt64) - 1;
    gdtr64.base  = (uint64_t)(uintptr_t)gdt64;

#if defined(__x86_64__) || defined(__i386__) /* FIX4_ARCH_GUARD */
    __asm__ volatile("lgdt %0" : : "m"(gdtr64));
#endif

    __asm__ volatile("mov $0x28, %%ax; ltr %%ax" : : : "rax");
}
