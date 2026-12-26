#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include "pas.h"

typedef struct {
    int is_mem;
    const RegDef *base;
    int32_t disp;
} Operand;

uint8_t make_modrm(uint8_t mod, uint8_t reg, uint8_t rm);
void emit8(uint8_t b);
void emit16(uint16_t v);
void emit32(uint32_t v);
void emit_size_prefix(uint8_t op_size);
void emit_alu_rr(uint8_t base_op, const RegDef *dst, const RegDef *src);
void emit_rm_r(uint8_t op, const RegDef *reg_op, const Operand *mem_op);

#endif
