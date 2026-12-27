#include "encoder.h"

uint8_t make_modrm(uint8_t mod, uint8_t reg, uint8_t rm) {
    return (uint8_t)(((mod & 3) << 6) | ((reg & 7) << 3) | (rm & 7));
}

void emit8(uint8_t b) {
    if (g_asm.pass == 2) {
        if (g_asm.out_len >= MAX_OUT) die("output buffer overflow");
        g_asm.outbuf[g_asm.out_len++] = b;
    }
    g_asm.pc++;
}

void emit16(uint16_t v) {
    emit8((uint8_t)(v & 0xFF));
    emit8((uint8_t)((v >> 8) & 0xFF));
}

void emit32(uint32_t v) {
    emit8((uint8_t)(v & 0xFF));
    emit8((uint8_t)((v >> 8) & 0xFF));
    emit8((uint8_t)((v >> 16) & 0xFF));
    emit8((uint8_t)((v >> 24) & 0xFF));
}

static void emit_rex_if_needed(uint8_t w, uint8_t reg_id, uint8_t idx_id, uint8_t rm_id) {
    uint8_t rex = 0x40;
    if (w) rex |= 0x08;
    if (reg_id >= 8) rex |= 0x04;
    if (idx_id >= 8) rex |= 0x02;
    if (rm_id >= 8) rex |= 0x01;
    if (rex != 0x40) emit8(rex);
}

void emit_size_prefix(uint8_t op_size) {
    if ((g_asm.bits == 16 && op_size == 4) ||
        ((g_asm.bits == 32 || g_asm.bits == 64) && op_size == 2))
        emit8(0x66);
}

void emit_alu_rr(uint8_t base_op, const RegDef *dst, const RegDef *src) {
    if (dst->size != src->size) die("operand size mismatch");
    if (dst->size == 1) {
        if (g_asm.bits == 64) emit_rex_if_needed(0, src->id, 0, dst->id);
        emit8(base_op);
    } else {
        emit_size_prefix(dst->size);
        if (g_asm.bits == 64) emit_rex_if_needed(dst->size == 8, src->id, 0, dst->id);
        emit8((uint8_t)(base_op + 1));
    }
    emit8(make_modrm(3, (uint8_t)(src->id & 7), (uint8_t)(dst->id & 7)));
}

/* Emit opcode + ModR/M (+SIB +disp) for 32/64-bit base-register memory operand */
void emit_rm_r(uint8_t op, const RegDef *reg_op, const Operand *mem_op) {
    if (!mem_op->base || (mem_op->base->size != 4 && mem_op->base->size != 8))
        die("memory base must be a 32/64-bit register");
    if (g_asm.bits == 16) emit8(0x67); /* address-size override */
    if (g_asm.bits == 64 && mem_op->base->size == 4) emit8(0x67);
    if (reg_op->size > 1) emit_size_prefix(reg_op->size);
    if (g_asm.bits == 64)
        emit_rex_if_needed(reg_op->size == 8, reg_op->id, 0, mem_op->base->id);
    emit8(op);

    uint8_t rm = (uint8_t)(mem_op->base->id & 7);
    int32_t d = mem_op->disp;
    uint8_t mod;
    if (d == 0 && rm != 5) mod = 0;       /* [reg], ebp/rbp/r13 need disp8=0 */
    else if (d >= -128 && d <= 127) mod = 1;
    else mod = 2;

    emit8(make_modrm(mod, (uint8_t)(reg_op->id & 7), rm));
    if (rm == 4) emit8(0x24); /* SIB byte for [esp/rsp/r12+disp] */
    if (mod == 1) emit8((uint8_t)(int8_t)d);
    else if (mod == 2) emit32((uint32_t)d);
}
