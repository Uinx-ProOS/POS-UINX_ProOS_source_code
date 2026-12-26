#ifndef PROOS_TC_AST64_H
#define PROOS_TC_AST64_H

#include <stdint.h>

#define AST64_MAX 64

typedef enum { AST_INT = 1, AST_VAR, AST_BINOP, AST_RET } ast64_kind_t;

typedef struct ast64_node {
    ast64_kind_t       kind;
    int64_t            ival;
    char               op;
    char               name[24];
    struct ast64_node *left;
    struct ast64_node *right;
} ast64_node_t;

typedef struct {
    ast64_node_t pool[AST64_MAX];
    int          used;
} ast64_arena_t;

void          ast64_init(ast64_arena_t *a);
ast64_node_t *ast64_int(ast64_arena_t *a, int64_t v);
ast64_node_t *ast64_binop(ast64_arena_t *a, char op, ast64_node_t *l, ast64_node_t *r);
int64_t       ast64_eval_const(const ast64_node_t *n, int *ok);

#endif
