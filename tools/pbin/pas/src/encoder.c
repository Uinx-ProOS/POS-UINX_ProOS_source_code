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

void emit_size_prefix(uint8_t op_size) {
    if ((g_asm.bits == 16 && op_size == 4) || (g_asm.bits == 32 && op_size == 2))
        emit8(0x66);
}

void emit_alu_rr(uint8_t base_op, const RegDef *dst, const RegDef *src) {
    if (dst->size != src->size) die("operand size mismatch");
    if (dst->size == 1) {
        emit8(base_op);
    } else {
        emit_size_prefix(dst->size);
        emit8((uint8_t)(base_op + 1));
    }
    emit8(make_modrm(3, src->id, dst->id));
}

/* Emit opcode + ModR/M (+SIB +disp) for 32-bit base-register memory operand */
void emit_rm_r(uint8_t op, const RegDef *reg_op, const Operand *mem_op) {
    if (!mem_op->base || mem_op->base->size != 4)
        die("memory base must be a 32-bit register");
    if (g_asm.bits == 16) emit8(0x67); /* address-size override */
    if (reg_op->size > 1) emit_size_prefix(reg_op->size);
    emit8(op);

    uint8_t rm = mem_op->base->id;
    int32_t d = mem_op->disp;
    uint8_t mod;
    if (d == 0 && rm != 5) mod = 0;       /* [reg], ebp needs disp8=0 */
    else if (d >= -128 && d <= 127) mod = 1;
    else mod = 2;

    emit8(make_modrm(mod, reg_op->id, rm));
    if (rm == 4) emit8(0x24); /* SIB byte for [esp+disp] */
    if (mod == 1) emit8((uint8_t)(int8_t)d);
    else if (mod == 2) emit32((uint32_t)d);
}
