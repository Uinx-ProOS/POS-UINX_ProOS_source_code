#include "rex64.h"

void asm64_init(asm64_buf_t *b, uint8_t *storage, size_t cap) {
    b->buf = storage;
    b->len = 0;
    b->cap = cap;
    b->error = 0;
}

void asm64_emit_u8(asm64_buf_t *b, uint8_t v) {
    if (!b || b->len >= b->cap) {
        if (b) b->error = 1;
        return;
    }
    b->buf[b->len++] = v;
}

void asm64_emit_u32(asm64_buf_t *b, uint32_t v) {
    asm64_emit_u8(b, (uint8_t)(v & 0xFFu));
    asm64_emit_u8(b, (uint8_t)((v >> 8) & 0xFFu));
    asm64_emit_u8(b, (uint8_t)((v >> 16) & 0xFFu));
    asm64_emit_u8(b, (uint8_t)((v >> 24) & 0xFFu));
}

void asm64_emit_u64(asm64_buf_t *b, uint64_t v) {
    asm64_emit_u32(b, (uint32_t)(v & 0xFFFFFFFFu));
    asm64_emit_u32(b, (uint32_t)((v >> 32) & 0xFFFFFFFFu));
}

static int eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca = (char)(ca + 32);
        if (cb >= 'A' && cb <= 'Z') cb = (char)(cb + 32);
        if (ca != cb) return 0;
        a++; b++;
    }
    return *a == *b;
}

reg64_t rex64_parse_reg(const char *name) {
    static const char *names[16] = {
        "rax","rcx","rdx","rbx","rsp","rbp","rsi","rdi",
        "r8","r9","r10","r11","r12","r13","r14","r15"
    };
    if (!name) return REG_NONE;
    for (int i = 0; i < 16; i++) {
        if (eq_ci(name, names[i])) return (reg64_t)i;
    }
    return REG_NONE;
}

uint8_t rex64_byte(int w, int r, int x, int b) {
    return (uint8_t)(0x40u | (w ? 8u : 0u) | (r ? 4u : 0u) | (x ? 2u : 0u) | (b ? 1u : 0u));
}

uint8_t rex64_modrm(uint8_t mod, uint8_t reg, uint8_t rm) {
    return (uint8_t)(((mod & 3u) << 6) | ((reg & 7u) << 3) | (rm & 7u));
}

static void emit_alu_rr(asm64_buf_t *b, uint8_t opcode, reg64_t dst, reg64_t src) {
    int r = ((int)src >> 3) & 1;
    int rm = ((int)dst >> 3) & 1;
    asm64_emit_u8(b, rex64_byte(1, r, 0, rm));
    asm64_emit_u8(b, opcode);
    asm64_emit_u8(b, rex64_modrm(3, (uint8_t)src, (uint8_t)dst));
}

void rex64_mov_rr(asm64_buf_t *b, reg64_t dst, reg64_t src) { emit_alu_rr(b, 0x89u, dst, src); }
void rex64_add_rr(asm64_buf_t *b, reg64_t dst, reg64_t src) { emit_alu_rr(b, 0x01u, dst, src); }
void rex64_sub_rr(asm64_buf_t *b, reg64_t dst, reg64_t src) { emit_alu_rr(b, 0x29u, dst, src); }
void rex64_xor_rr(asm64_buf_t *b, reg64_t dst, reg64_t src) { emit_alu_rr(b, 0x31u, dst, src); }
void rex64_cmp_rr(asm64_buf_t *b, reg64_t dst, reg64_t src) { emit_alu_rr(b, 0x39u, dst, src); }

void rex64_mov_ri64(asm64_buf_t *b, reg64_t dst, uint64_t imm) {
    int ext = ((int)dst >> 3) & 1;
    asm64_emit_u8(b, rex64_byte(1, 0, 0, ext));
    asm64_emit_u8(b, (uint8_t)(0xB8u + ((uint8_t)dst & 7u)));
    asm64_emit_u64(b, imm);
}

void rex64_sub_ri32(asm64_buf_t *b, reg64_t dst, int32_t imm) {
    int ext = ((int)dst >> 3) & 1;
    asm64_emit_u8(b, rex64_byte(1, 0, 0, ext));
    asm64_emit_u8(b, 0x81u);
    asm64_emit_u8(b, rex64_modrm(3, 5u, (uint8_t)dst));
    asm64_emit_u32(b, (uint32_t)imm);
}

void rex64_push(asm64_buf_t *b, reg64_t reg) {
    if ((int)reg >= 8) asm64_emit_u8(b, rex64_byte(0, 0, 0, 1));
    asm64_emit_u8(b, (uint8_t)(0x50u + ((uint8_t)reg & 7u)));
}

void rex64_pop(asm64_buf_t *b, reg64_t reg) {
    if ((int)reg >= 8) asm64_emit_u8(b, rex64_byte(0, 0, 0, 1));
    asm64_emit_u8(b, (uint8_t)(0x58u + ((uint8_t)reg & 7u)));
}

void rex64_ret(asm64_buf_t *b)     { asm64_emit_u8(b, 0xC3u); }
void rex64_nop(asm64_buf_t *b)     { asm64_emit_u8(b, 0x90u); }
void rex64_syscall(asm64_buf_t *b) { asm64_emit_u8(b, 0x0Fu); asm64_emit_u8(b, 0x05u); }

size_t rex64_call_rel32(asm64_buf_t *b, int32_t disp) {
    asm64_emit_u8(b, 0xE8u);
    size_t reloc_off = b->len;
    asm64_emit_u32(b, (uint32_t)disp);
    return reloc_off;
}

size_t rex64_jmp_rel32(asm64_buf_t *b, int32_t disp) {
    asm64_emit_u8(b, 0xE9u);
    size_t reloc_off = b->len;
    asm64_emit_u32(b, (uint32_t)disp);
    return reloc_off;
}

size_t rex64_lea_rip_rel32(asm64_buf_t *b, reg64_t dst, int32_t disp) {
    int r = ((int)dst >> 3) & 1;
    asm64_emit_u8(b, rex64_byte(1, r, 0, 0));
    asm64_emit_u8(b, 0x8Du);
    asm64_emit_u8(b, rex64_modrm(0, (uint8_t)dst, 5u));
    size_t reloc_off = b->len;
    asm64_emit_u32(b, (uint32_t)disp);
    return reloc_off;
}
