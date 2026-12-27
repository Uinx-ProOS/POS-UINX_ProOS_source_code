/* ProOS System V AMD64 ABI & PELF v2 Relocation Emitter — GPL-3.0-or-later */
#include "sysv_emit64.h"
#include <stdio.h>

static const char *const kArgRegs[6] = {
    "rdi", "rsi", "rdx", "rcx", "r8", "r9"
};

const char *sysv_arg_reg64(int arg_index) {
    if (arg_index < 0 || arg_index >= 6) return NULL;
    return kArgRegs[arg_index];
}

int sysv_stack_args_count(int total_args) {
    return (total_args > 6) ? (total_args - 6) : 0;
}

uint32_t sysv_aligned_frame_size(uint32_t local_bytes) {
    /* Maintain 16-byte RSP alignment after `push rbp` (8 bytes pushed by call + 8 by push rbp). */
    return (local_bytes + 15U) & ~15U;
}

int sysv_emit_prologue(char *buf, size_t cap, uint32_t local_bytes) {
    if (!buf || cap == 0) return -1;
    uint32_t frame = sysv_aligned_frame_size(local_bytes);
    if (frame > 0) {
        return snprintf(buf, cap, "    push rbp\n    mov rbp, rsp\n    sub rsp, %u\n", frame);
    }
    return snprintf(buf, cap, "    push rbp\n    mov rbp, rsp\n");
}

int sysv_emit_epilogue(char *buf, size_t cap, uint32_t local_bytes) {
    if (!buf || cap == 0) return -1;
    uint32_t frame = sysv_aligned_frame_size(local_bytes);
    if (frame > 0) {
        return snprintf(buf, cap, "    add rsp, %u\n    pop rbp\n    ret\n", frame);
    }
    return snprintf(buf, cap, "    pop rbp\n    ret\n");
}

int sysv_encode_reloc(sysv_pelf_reloc_t *out, uint64_t off,
                      uint32_t sym_idx, sysv_reloc_kind_t kind, int64_t addend) {
    if (!out) return -1;
    if (kind != SYSV_RELOC_ABS64 && kind != SYSV_RELOC_PC32 && kind != SYSV_RELOC_PLT32) {
        return -2;
    }
    out->offset = off;
    out->sym_index = sym_idx;
    out->kind = (uint16_t)kind;
    out->addend = addend;
    return 0;
}
