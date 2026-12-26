#include "tc2/opt_constfold64.h"

int cf_fold_binary(cf_op_t op, cf_operand_t a, cf_operand_t b, cf_operand_t *out) {
    if (!out) return -1;
    if (a.is_const && b.is_const) {
        out->is_const = 1;
        switch (op) {
            case CF_ADD: out->val = a.val + b.val; return 1;
            case CF_SUB: out->val = a.val - b.val; return 1;
            case CF_MUL: out->val = a.val * b.val; return 1;
            case CF_DIV: if (b.val == 0) return 0; out->val = a.val / b.val; return 1;
            case CF_AND: out->val = a.val & b.val; return 1;
            case CF_OR:  out->val = a.val | b.val; return 1;
            case CF_XOR: out->val = a.val ^ b.val; return 1;
        }
    }
    /* Algebraic identities */
    if (op == CF_MUL && ((a.is_const && a.val == 0) || (b.is_const && b.val == 0))) {
        out->is_const = 1; out->val = 0; return 1;
    }
    if (op == CF_AND && ((a.is_const && a.val == 0) || (b.is_const && b.val == 0))) {
        out->is_const = 1; out->val = 0; return 1;
    }
    return 0;
}
