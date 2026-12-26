/* Proel x86_64 syscall/sysretq entry trampoline */
.section .text
.code64
.global syscall64_entry
.extern syscall64_dispatch

syscall64_entry:
    /* On entry: rax=num, rdi=a1, rsi=a2, rdx=a3, r10=a4, r8=a5, r9=a6, rcx=user rip, r11=user rflags */
    push %rcx
    push %r11
    push %rbp
    push %rbx
    push %r12
    push %r13
    push %r14
    push %r15

    /* Rearrange arguments for SysV AMD64 C call:
       dispatch(num=rdi, a1=rsi, a2=rdx, a3=rcx, a4=r8, a5=r9, a6=[rsp]) */
    push %r9                    /* 7th arg (a6) on stack */
    mov %r8,  %r9               /* a5 */
    mov %r10, %r8               /* a4 */
    mov %rdx, %rcx              /* a3 */
    mov %rsi, %rdx              /* a2 */
    mov %rdi, %rsi              /* a1 */
    mov %rax, %rdi              /* num */
    call syscall64_dispatch
    add $8, %rsp

    pop %r15
    pop %r14
    pop %r13
    pop %r12
    pop %rbx
    pop %rbp
    pop %r11
    pop %rcx
    sysretq
