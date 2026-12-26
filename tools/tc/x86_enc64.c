#include "tc/x86_enc64.h"

static int emit1(x86_buf_t *b, uint8_t v) {
    if (!b || b->len >= b->cap) return -1;
    b->buf[b->len++] = v;
    return 0;
}

void x86_buf_init(x86_buf_t *b, uint8_t *mem, uint32_t cap) {
    if (!b) return;
    b->buf = mem;
    b->cap = cap;
    b->len = 0;
}

int x86_emit_ret(x86_buf_t *b) { return emit1(b, 0xC3u); }
int x86_emit_nop(x86_buf_t *b) { return emit1(b, 0x90u); }

int x86_emit_mov_r64_imm32(x86_buf_t *b, uint8_t reg, uint32_t imm) {
    uint8_t rex = (uint8_t)(0x48u | ((reg >> 3) & 1u));
    if (emit1(b, rex) || emit1(b, 0xC7u) || emit1(b, (uint8_t)(0xC0u | (reg & 7u)))) return -1;
    for (int i = 0; i < 4; i++) {
        if (emit1(b, (uint8_t)((imm >> (i * 8)) & 0xFFu))) return -1;
    }
    return 0;
}

int x86_emit_add_r64_r64(x86_buf_t *b, uint8_t dst, uint8_t src) {
    uint8_t rex = (uint8_t)(0x48u | (((src >> 3) & 1u) << 2) | ((dst >> 3) & 1u));
    uint8_t modrm = (uint8_t)(0xC0u | ((src & 7u) << 3) | (dst & 7u));
    if (emit1(b, rex) || emit1(b, 0x01u) || emit1(b, modrm)) return -1;
    return 0;
}
