#ifndef PROOS_IR64_H
#define PROOS_IR64_H

#include <stdint.h>
#include <stdio.h>

#define IR_MAX_INSTRS 2048
#define IR_MAX_FUNCS  128

typedef enum {
    IR_NOP = 0,
    IR_CONST,
    IR_MOV,
    IR_ADD,
    IR_SUB,
    IR_MUL,
    IR_DIV,
    IR_AND,
    IR_OR,
    IR_XOR,
    IR_CMP_EQ,
    IR_CMP_LT,
    IR_LABEL,
    IR_JMP,
    IR_BZ,
    IR_CALL,
    IR_RET,
    IR_LOAD_GLOBAL,
    IR_STORE_GLOBAL
} ir_op_t;

typedef struct {
    ir_op_t  op;
    int      dst;
    int      a;
    int      b;
    int64_t  imm;
    char     sym[64];
} ir_instr_t;

typedef struct {
    char     name[64];
    int      param_count;
    int      start_idx;
    int      end_idx;
    int      is_global;
} ir_func_t;

typedef struct {
    ir_instr_t instrs[IR_MAX_INSTRS];
    int        ninstr;
    ir_func_t  funcs[IR_MAX_FUNCS];
    int        nfuncs;
    int        next_vreg;
} ir_module_t;

void ir64_init(ir_module_t *m);
int  ir64_new_vreg(ir_module_t *m);
int  ir64_begin_func(ir_module_t *m, const char *name, int param_count, int is_global);
void ir64_end_func(ir_module_t *m, int func_idx);
int  ir64_emit(ir_module_t *m, ir_op_t op, int dst, int a, int b, int64_t imm, const char *sym);
int  ir64_fold_constants(ir_module_t *m);
void ir64_emit_asm(const ir_module_t *m, FILE *out);

#endif
