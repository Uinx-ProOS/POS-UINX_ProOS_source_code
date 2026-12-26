#include "pvem.h"
#include <stdio.h>
#include <string.h>

static void set_flags_add(pvem_vm_t *vm, uint64_t a, uint64_t b, uint64_t r) {
    uint64_t f = vm->rflags & ~(PVEM_FLAG_ZF | PVEM_FLAG_SF | PVEM_FLAG_CF | PVEM_FLAG_OF);
    if (r == 0) f |= PVEM_FLAG_ZF;
    if (r & (1ULL << 63)) f |= PVEM_FLAG_SF;
    if (r < a) f |= PVEM_FLAG_CF;
    if (((~(a ^ b)) & (a ^ r)) & (1ULL << 63)) f |= PVEM_FLAG_OF;
    vm->rflags = f;
}

static void set_flags_sub(pvem_vm_t *vm, uint64_t a, uint64_t b, uint64_t r) {
    uint64_t f = vm->rflags & ~(PVEM_FLAG_ZF | PVEM_FLAG_SF | PVEM_FLAG_CF | PVEM_FLAG_OF);
    if (r == 0) f |= PVEM_FLAG_ZF;
    if (r & (1ULL << 63)) f |= PVEM_FLAG_SF;
    if (a < b) f |= PVEM_FLAG_CF;
    if (((a ^ b) & (a ^ r)) & (1ULL << 63)) f |= PVEM_FLAG_OF;
    vm->rflags = f;
}

static void set_flags_logic(pvem_vm_t *vm, uint64_t r) {
    uint64_t f = vm->rflags & ~(PVEM_FLAG_ZF | PVEM_FLAG_SF | PVEM_FLAG_CF | PVEM_FLAG_OF);
    if (r == 0) f |= PVEM_FLAG_ZF;
    if (r & (1ULL << 63)) f |= PVEM_FLAG_SF;
    vm->rflags = f;
}

static int fetch8(pvem_vm_t *vm, uint8_t *out) {
    int rc = pvem_mem_read8(vm, vm->rip, out);
    if (rc == PVEM_OK) vm->rip++;
    return rc;
}

static int fetch32(pvem_vm_t *vm, uint32_t *out) {
    int rc = pvem_mem_read32(vm, vm->rip, out);
    if (rc == PVEM_OK) vm->rip += 4;
    return rc;
}

static int fetch64(pvem_vm_t *vm, uint64_t *out) {
    int rc = pvem_mem_read64(vm, vm->rip, out);
    if (rc == PVEM_OK) vm->rip += 8;
    return rc;
}

void pvem_vm_init(pvem_vm_t *vm) {
    if (!vm) return;
    memset(vm, 0, sizeof(*vm));
    vm->rflags = PVEM_FLAG_IF;
    vm->max_steps = 1000000ULL;
}

int pvem_vm_setup(pvem_vm_t *vm, size_t ram_kb, int echo_stdout) {
    pvem_vm_init(vm);
    if (pvem_mem_init(vm, ram_kb * 1024u) != 0) return -1;
    pvem_uart_init(&vm->uart, echo_stdout);
    vm->regs[REG_RSP] = vm->ram_size - 16u;
    return 0;
}

void pvem_vm_destroy(pvem_vm_t *vm) {
    if (!vm) return;
    pvem_mem_free(vm);
    pvem_disk_free(&vm->disk);
}

static int do_push(pvem_vm_t *vm, uint64_t v) {
    if (vm->regs[REG_RSP] < 8u) return PVEM_FAULT_STACK;
    vm->regs[REG_RSP] -= 8u;
    return pvem_mem_write64(vm, vm->regs[REG_RSP], v);
}

static int do_pop(pvem_vm_t *vm, uint64_t *out) {
    int rc = pvem_mem_read64(vm, vm->regs[REG_RSP], out);
    if (rc == PVEM_OK) vm->regs[REG_RSP] += 8u;
    return rc;
}

static void handle_syscall(pvem_vm_t *vm) {
    uint64_t num = vm->regs[REG_RAX];
    if (num == 1) { /* sys_write(fd, buf, len) */
        uint64_t buf = vm->regs[REG_RSI];
        uint64_t len = vm->regs[REG_RDX];
        uint64_t written = 0;
        for (uint64_t i = 0; i < len; i++) {
            uint8_t ch = 0;
            if (pvem_mem_read8(vm, buf + i, &ch) != PVEM_OK) break;
            pvem_port_out8(vm, PVEM_UART_PORT, ch);
            written++;
        }
        vm->regs[REG_RAX] = written;
    } else if (num == 60) { /* sys_exit(code) */
        vm->exit_code = (int)(vm->regs[REG_RDI] & 0xFFu);
        vm->halted = 1;
    } else if (num == 100) { /* sys_steps() */
        vm->regs[REG_RAX] = vm->steps;
    } else {
        vm->regs[REG_RAX] = (uint64_t)(int64_t)-38; /* ENOSYS */
    }
}

int pvem_cpu_step(pvem_vm_t *vm) {
    if (!vm || vm->halted) return PVEM_HALTED;
    if (vm->steps >= vm->max_steps) {
        vm->fault = PVEM_FAULT_STEP_LIMIT;
        return PVEM_FAULT_STEP_LIMIT;
    }
    uint64_t start_rip = vm->rip;
    uint8_t rex = 0, op = 0;
    int rc = fetch8(vm, &op);
    if (rc != PVEM_OK) { vm->fault = rc; return rc; }

    /* Optional REX prefix (0x40..0x4F) */
    if (op >= 0x40u && op <= 0x4Fu) {
        rex = op;
        rc = fetch8(vm, &op);
        if (rc != PVEM_OK) { vm->fault = rc; return rc; }
    }
    uint8_t rex_b = (uint8_t)((rex & 1u) << 3);
    uint8_t rex_r = (uint8_t)((rex & 4u) << 1);

    if (vm->trace) {
        fprintf(stderr, "[pvem] step=%llu rip=0x%08llx rex=0x%02x op=0x%02x\n",
                (unsigned long long)vm->steps, (unsigned long long)start_rip, rex, op);
    }
    vm->steps++;

    switch (op) {
        case 0x90u: /* NOP */
            return PVEM_OK;
        case 0xF4u: /* HLT */
            vm->halted = 1;
            return PVEM_HALTED;
        case 0x50u: case 0x51u: case 0x52u: case 0x53u:
        case 0x54u: case 0x55u: case 0x56u: case 0x57u: /* PUSH r64 */
            rc = do_push(vm, vm->regs[(op - 0x50u) | rex_b]);
            return rc;
        case 0x58u: case 0x59u: case 0x5Au: case 0x5Bu:
        case 0x5Cu: case 0x5Du: case 0x5Eu: case 0x5Fu: /* POP r64 */
            rc = do_pop(vm, &vm->regs[(op - 0x58u) | rex_b]);
            return rc;
        case 0xB8u: case 0xB9u: case 0xBAu: case 0xBBu:
        case 0xBCu: case 0xBDu: case 0xBEu: case 0xBFu: { /* MOV r, imm32/imm64 */
            int reg = (op - 0xB8u) | rex_b;
            if (rex & 0x08u) {
                uint64_t imm = 0;
                if ((rc = fetch64(vm, &imm)) != PVEM_OK) return rc;
                vm->regs[reg] = imm;
            } else {
                uint32_t imm = 0;
                if ((rc = fetch32(vm, &imm)) != PVEM_OK) return rc;
                vm->regs[reg] = imm;
            }
            return PVEM_OK;
        }
        case 0xC7u: { /* MOV r64, sign-ext imm32 (modrm=11000reg) */
            uint8_t modrm = 0;
            uint32_t imm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((rc = fetch32(vm, &imm)) != PVEM_OK) return rc;
            if ((modrm & 0xF8u) == 0xC0u) {
                int dst = (modrm & 7u) | rex_b;
                vm->regs[dst] = (uint64_t)(int64_t)(int32_t)imm;
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x89u: { /* MOV r/m, r */
            uint8_t modrm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) == 0xC0u) {
                int src = ((modrm >> 3) & 7u) | rex_r;
                int dst = (modrm & 7u) | rex_b;
                vm->regs[dst] = vm->regs[src];
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x01u: { /* ADD r, r */
            uint8_t modrm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) == 0xC0u) {
                int src = ((modrm >> 3) & 7u) | rex_r;
                int dst = (modrm & 7u) | rex_b;
                uint64_t a = vm->regs[dst], b = vm->regs[src];
                uint64_t r = a + b;
                vm->regs[dst] = r;
                set_flags_add(vm, a, b, r);
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x29u: { /* SUB r, r */
            uint8_t modrm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) == 0xC0u) {
                int src = ((modrm >> 3) & 7u) | rex_r;
                int dst = (modrm & 7u) | rex_b;
                uint64_t a = vm->regs[dst], b = vm->regs[src];
                uint64_t r = a - b;
                vm->regs[dst] = r;
                set_flags_sub(vm, a, b, r);
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x31u: { /* XOR r, r */
            uint8_t modrm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) == 0xC0u) {
                int src = ((modrm >> 3) & 7u) | rex_r;
                int dst = (modrm & 7u) | rex_b;
                vm->regs[dst] ^= vm->regs[src];
                set_flags_logic(vm, vm->regs[dst]);
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x39u: { /* CMP r, r */
            uint8_t modrm = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) == 0xC0u) {
                int src = ((modrm >> 3) & 7u) | rex_r;
                int dst = (modrm & 7u) | rex_b;
                set_flags_sub(vm, vm->regs[dst], vm->regs[src], vm->regs[dst] - vm->regs[src]);
                return PVEM_OK;
            }
            return PVEM_FAULT_UD;
        }
        case 0x83u: { /* ADD/SUB/CMP r, imm8 */
            uint8_t modrm = 0, imm8 = 0;
            if ((rc = fetch8(vm, &modrm)) != PVEM_OK) return rc;
            if ((rc = fetch8(vm, &imm8)) != PVEM_OK) return rc;
            if ((modrm & 0xC0u) != 0xC0u) return PVEM_FAULT_UD;
            int reg = (modrm & 7u) | rex_b;
            int grp = (modrm >> 3) & 7u;
            uint64_t a = vm->regs[reg];
            uint64_t b = (uint64_t)(int64_t)(int8_t)imm8;
            if (grp == 0) { uint64_t r = a + b; vm->regs[reg] = r; set_flags_add(vm, a, b, r); return PVEM_OK; }
            if (grp == 5) { uint64_t r = a - b; vm->regs[reg] = r; set_flags_sub(vm, a, b, r); return PVEM_OK; }
            if (grp == 7) { set_flags_sub(vm, a, b, a - b); return PVEM_OK; }
            return PVEM_FAULT_UD;
        }
        case 0xEBu: { /* JMP rel8 */
            uint8_t rel = 0;
            if ((rc = fetch8(vm, &rel)) != PVEM_OK) return rc;
            vm->rip += (uint64_t)(int64_t)(int8_t)rel;
            return PVEM_OK;
        }
        case 0xE9u: { /* JMP rel32 */
            uint32_t rel = 0;
            if ((rc = fetch32(vm, &rel)) != PVEM_OK) return rc;
            vm->rip += (uint64_t)(int64_t)(int32_t)rel;
            return PVEM_OK;
        }
        case 0x74u: { /* JE rel8 */
            uint8_t rel = 0;
            if ((rc = fetch8(vm, &rel)) != PVEM_OK) return rc;
            if (vm->rflags & PVEM_FLAG_ZF) vm->rip += (uint64_t)(int64_t)(int8_t)rel;
            return PVEM_OK;
        }
        case 0x75u: { /* JNE rel8 */
            uint8_t rel = 0;
            if ((rc = fetch8(vm, &rel)) != PVEM_OK) return rc;
            if (!(vm->rflags & PVEM_FLAG_ZF)) vm->rip += (uint64_t)(int64_t)(int8_t)rel;
            return PVEM_OK;
        }
        case 0xE8u: { /* CALL rel32 */
            uint32_t rel = 0;
            if ((rc = fetch32(vm, &rel)) != PVEM_OK) return rc;
            if ((rc = do_push(vm, vm->rip)) != PVEM_OK) return rc;
            vm->rip += (uint64_t)(int64_t)(int32_t)rel;
            return PVEM_OK;
        }
        case 0xC3u: /* RET */
            return do_pop(vm, &vm->rip);
        case 0xEEu: /* OUT dx, al */
            pvem_port_out8(vm, (uint16_t)(vm->regs[REG_RDX] & 0xFFFFu), (uint8_t)(vm->regs[REG_RAX] & 0xFFu));
            return PVEM_OK;
        case 0xECu: /* IN al, dx */
            vm->regs[REG_RAX] = (vm->regs[REG_RAX] & ~0xFFULL) |
                                pvem_port_in8(vm, (uint16_t)(vm->regs[REG_RDX] & 0xFFFFu));
            return PVEM_OK;
        case 0x0Fu: { /* 2-byte opcodes */
            uint8_t op2 = 0;
            if ((rc = fetch8(vm, &op2)) != PVEM_OK) return rc;
            if (op2 == 0x05u) { /* SYSCALL */
                handle_syscall(vm);
                return vm->halted ? PVEM_HALTED : PVEM_OK;
            }
            if (op2 == 0xA2u) { /* CPUID */
                vm->regs[REG_RAX] = 1;
                vm->regs[REG_RBX] = 0x5056454Du; /* "PVEM" */
                vm->regs[REG_RCX] = 0x6F725000u;
                vm->regs[REG_RDX] = 0x36342D31u; /* "1-46" */
                return PVEM_OK;
            }
            vm->fault = PVEM_FAULT_UD;
            return PVEM_FAULT_UD;
        }
        default:
            vm->fault = PVEM_FAULT_UD;
            return PVEM_FAULT_UD;
    }
}

int pvem_cpu_run(pvem_vm_t *vm) {
    if (!vm) return PVEM_FAULT_OOB;
    for (;;) {
        int rc = pvem_cpu_step(vm);
        if (rc == PVEM_HALTED) return PVEM_OK;
        if (rc != PVEM_OK) return rc;
    }
}

void pvem_dump_regs(const pvem_vm_t *vm) {
    if (!vm) return;
    static const char *names[16] = {
        "RAX","RCX","RDX","RBX","RSP","RBP","RSI","RDI",
        "R8 ","R9 ","R10","R11","R12","R13","R14","R15"
    };
    fprintf(stderr, "=== PVEM v%s Register Dump (steps=%llu, exit=%d) ===\n",
            PVEM_VERSION, (unsigned long long)vm->steps, vm->exit_code);
    fprintf(stderr, "RIP=0x%016llx RFLAGS=0x%08llx\n",
            (unsigned long long)vm->rip, (unsigned long long)vm->rflags);
    for (int i = 0; i < 16; i += 2) {
        fprintf(stderr, "%s=0x%016llx  %s=0x%016llx\n",
                names[i], (unsigned long long)vm->regs[i],
                names[i + 1], (unsigned long long)vm->regs[i + 1]);
    }
}
