/*
 * ring3.S - Real x86_64 Ring 0 -> Ring 3 iretq trampoline
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
.section .text
.global ring3_enter
.type ring3_enter, @function

/* void ring3_enter(uint64_t user_rip /* rdi */, uint64_t user_rsp /* rsi */) */
ring3_enter:
    cli
    mov $0x23, %ax        /* GDT_USER_DS (0x20 | RPL 3) */
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs

    pushq $0x23           /* SS */
    pushq %rsi            /* RSP */
    pushfq
    popq %rax
    orq $0x200, %rax      /* Enable IF (interrupts) in Ring 3 */
    pushq %rax            /* RFLAGS */
    pushq $0x1B           /* CS: GDT_USER_CS (0x18 | RPL 3) */
    pushq %rdi            /* RIP */
    iretq
.size ring3_enter, .-ring3_enter
