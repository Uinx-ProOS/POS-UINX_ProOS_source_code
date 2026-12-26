/* Proel x86_64 Long Mode Bootstrap (Multiboot1/2 compatible 32->64 transition) */
.section .multiboot
.align 8
mb_header:
    .long 0xE85250D6            /* Multiboot2 magic */
    .long 0                     /* arch = i386 entry */
    .long mb_end - mb_header
    .long -(0xE85250D6 + 0 + (mb_end - mb_header))
    .short 0, 0
    .long 8
mb_end:

.section .bss
.align 4096
pml4_table: .skip 4096
pdpt_table: .skip 4096
pd_table:   .skip 4096
stack_bottom: .skip 16384
stack_top:

.section .rodata
.align 8
gdt64_boot:
    .quad 0x0000000000000000    /* null */
    .quad 0x00AF9A000000FFFF    /* 64-bit kernel code (0x08) */
    .quad 0x00CF92000000FFFF    /* 64-bit kernel data (0x10) */
gdt64_boot_ptr:
    .word gdt64_boot_ptr - gdt64_boot - 1
    .quad gdt64_boot

.section .text
.code32
.global _start
_start:
    cli
    mov $stack_top, %esp
    mov %eax, %edi              /* preserve mb magic */
    mov %ebx, %esi              /* preserve mb info */

    /* Build identity map for first 1 GiB using 512 x 2 MiB pages */
    mov $pdpt_table, %eax
    or $0x03, %eax
    mov %eax, pml4_table

    mov $pd_table, %eax
    or $0x03, %eax
    mov %eax, pdpt_table

    xor %ecx, %ecx
.map_pd:
    mov %ecx, %eax
    shl $21, %eax
    or $0x83, %eax              /* Present | Writable | Huge (2 MiB) */
    mov %eax, pd_table(,%ecx,8)
    inc %ecx
    cmp $512, %ecx
    jne .map_pd

    /* Enable PAE in CR4 */
    mov %cr4, %eax
    or $(1 << 5), %eax
    mov %eax, %cr4

    /* Load PML4 into CR3 */
    mov $pml4_table, %eax
    mov %eax, %cr3

    /* Enable Long Mode (LME) + SCE (syscall) in IA32_EFER */
    mov $0xC0000080, %ecx
    rdmsr
    or $((1 << 8) | (1 << 0)), %eax
    wrmsr

    /* Enable Paging in CR0 */
    mov %cr0, %eax
    or $(1 << 31), %eax
    mov %eax, %cr0

    lgdt gdt64_boot_ptr
    ljmp $0x08, $long_mode_entry

.code64
long_mode_entry:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    mov $stack_top, %rsp
    and $~0xF, %rsp
    call kmain64
.halt64:
    hlt
    jmp .halt64
