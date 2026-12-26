#include "pvem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int pvem_load_file(pvem_vm_t *vm, const char *path, uint64_t load_addr) {
    if (!vm || !path) return -1;
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return -1; }
    long sz = ftell(f);
    if (sz <= 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return -1; }
    if (load_addr + (uint64_t)sz > vm->ram_size) { fclose(f); return -2; }
    size_t n = fread(vm->ram + load_addr, 1, (size_t)sz, f);
    fclose(f);
    if (n != (size_t)sz) return -1;
    vm->rip = load_addr;
    return 0;
}

int pvem_selftest(int trace, int dump_regs) {
    pvem_vm_t vm;
    if (pvem_vm_setup(&vm, PVEM_DEFAULT_RAM_KB, 1) != 0) return -1;
    vm.trace = trace;

    /* Load message string at 0x2000 */
    const char *msg = "Hello from PVEM (Pro Virtual Emulator)!\n";
    size_t mlen = strlen(msg);
    pvem_mem_load(&vm, 0x2000u, (const uint8_t *)msg, mlen);

    /* Real x86-64 machine code loaded at 0x1000:
     *   mov rax, 1       (sys_write)
     *   mov rdi, 1       (stdout)
     *   mov rsi, 0x2000  (msg addr)
     *   mov rdx, mlen    (len)
     *   syscall
     *   mov rbx, 20
     *   mov rcx, 22
     *   add rbx, rcx     (rbx = 42)
     *   mov rax, 60      (sys_exit)
     *   mov rdi, rbx     (exit code = 42)
     *   syscall
     */
    uint8_t code[] = {
        0x48, 0xC7, 0xC0, 0x01, 0x00, 0x00, 0x00,
        0x48, 0xC7, 0xC7, 0x01, 0x00, 0x00, 0x00,
        0x48, 0xC7, 0xC6, 0x00, 0x20, 0x00, 0x00,
        0x48, 0xC7, 0xC2, (uint8_t)mlen, 0x00, 0x00, 0x00,
        0x0F, 0x05,
        0x48, 0xC7, 0xC3, 0x14, 0x00, 0x00, 0x00,
        0x48, 0xC7, 0xC1, 0x16, 0x00, 0x00, 0x00,
        0x48, 0x01, 0xCB,
        0x48, 0xC7, 0xC0, 0x3C, 0x00, 0x00, 0x00,
        0x48, 0x89, 0xDF,
        0x0F, 0x05
    };
    pvem_mem_load(&vm, 0x1000u, code, sizeof(code));
    vm.rip = 0x1000u;

    int rc = pvem_cpu_run(&vm);
    if (dump_regs) pvem_dump_regs(&vm);

    int ok = (rc == PVEM_OK && vm.exit_code == 42 && vm.regs[REG_RBX] == 42 && vm.uart.tx_bytes == mlen);
    pvem_vm_destroy(&vm);
    if (!ok) return -1;
    fprintf(stderr, "[PASS] pvem selftest ok (exit=%d, uart_tx=%zu bytes)\n", 42, mlen);
    return 0;
}
