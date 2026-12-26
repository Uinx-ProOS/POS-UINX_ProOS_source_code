#include "tc/ast64.h"
#include <string.h>

void ast64_init(ast64_arena_t *a) {
    if (!a) return;
    memset(a, 0, sizeof(*a));
}

ast64_node_t *ast64_int(ast64_arena_t *a, int64_t v) {
    if (!a || a->used >= AST64_MAX) return NULL;
    ast64_node_t *n = &a->pool[a->used++];
    memset(n, 0, sizeof(*n));
    n->kind = AST_INT;
    n->ival = v;
    return n;
}

ast64_node_t *ast64_binop(ast64_arena_t *a, char op, ast64_node_t *l, ast64_node_t *r) {
    if (!a || a->used >= AST64_MAX) return NULL;
    ast64_node_t *n = &a->pool[a->used++];
    memset(n, 0, sizeof(*n));
    n->kind = AST_BINOP;
    n->op = op;
    n->left = l;
    n->right = r;
    return n;
}

int64_t ast64_eval_const(const ast64_node_t *n, int *ok) {
    if (!n) { if (ok) *ok = 0; return 0; }
    if (n->kind == AST_INT) { if (ok) *ok = 1; return n->ival; }
    if (n->kind == AST_BINOP) {
        int okl = 0, okr = 0;
        int64_t lv = ast64_eval_const(n->left, &okl);
        int64_t rv = ast64_eval_const(n->right, &okr);
        if (!okl || !okr) { if (ok) *ok = 0; return 0; }
        if (ok) *ok = 1;
        switch (n->op) {
            case '+': return lv + rv;
            case '-': return lv - rv;
            case '*': return lv * rv;
            case '/': if (rv == 0) { if (ok) *ok = 0; return 0; } return lv / rv;
            default: break;
        }
    }
    if (ok) *ok = 0;
    return 0;
}
