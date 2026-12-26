/* prboot Stage-1 MBR (16-bit Real Mode, 512 bytes with 0xAA55 signature) */
.code16
.global _start
_start:
    cli
    xor %ax, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    mov $0x7C00, %sp
    sti

    mov $msg, %si
.print:
    lodsb
    test %al, %al
    jz .halt
    mov $0x0E, %ah
    int $0x10
    jmp .print

.halt:
    hlt
    jmp .halt

msg:
    .asciz "prboot 0.1.0-x64 loading Proel...\r\n"

.org 510
.word 0xAA55
