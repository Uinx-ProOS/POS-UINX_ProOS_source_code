#ifndef PROOS_TC2_OPT_CONSTFOLD64_H
#define PROOS_TC2_OPT_CONSTFOLD64_H
#include <stdint.h>
typedef enum { CF_ADD, CF_SUB, CF_MUL, CF_DIV, CF_AND, CF_OR, CF_XOR } cf_op_t;
typedef struct {
    int      is_const;
    int64_t  val;
} cf_operand_t;
int cf_fold_binary(cf_op_t op, cf_operand_t a, cf_operand_t b, cf_operand_t *out);
#endif
