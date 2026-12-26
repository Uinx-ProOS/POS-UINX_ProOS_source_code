#ifndef PROOS_TC_PEEPHOLE64_H
#define PROOS_TC_PEEPHOLE64_H

#include <stdint.h>

typedef enum { PH_NOP = 0, PH_MOV_IMM, PH_MOV_REG, PH_ADD_IMM, PH_MUL_IMM } ph_op_t;

typedef struct {
    ph_op_t op;
    int     dst;
    int     src;
    int64_t imm;
} ph_insn_t;

int peephole64_optimize(ph_insn_t *insns, int count);

#endif
