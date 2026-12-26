#ifndef PCC_AST_H
#define PCC_AST_H

#define MAX_ARGS      8
#define MAX_VARS      128
#define MAX_FIELDS    32
#define MAX_STRUCTS   64
#define MAX_TYPEDEFS  64
#define MAX_ENUMS     128
#define MAX_CASES     64

typedef enum {
    EXPR_NUM,
    EXPR_VAR,
    EXPR_CALL,
    EXPR_BINOP,
    EXPR_ASSIGN,
    EXPR_DEREF,
    EXPR_ADDR,
    EXPR_DEREF_ASSIGN,
    EXPR_STR,
    EXPR_MEMBER,
    EXPR_MEMBER_ASSIGN
} ExprKind;

typedef struct Expr {
    ExprKind kind;
    int line;
    long num;
    char name[64];
    char str[128];
    int op;
    int field_off;
    int is_ptr_member;
    struct Expr *left;
    struct Expr *right;
    struct Expr *args[MAX_ARGS];
    int arg_count;
} Expr;

typedef enum {
    STMT_RETURN,
    STMT_EXPR,
    STMT_VAR,
    STMT_ASM,
    STMT_IF,
    STMT_WHILE,
    STMT_DOWHILE,
    STMT_SWITCH,
    STMT_CASE,
    STMT_DEFAULT,
    STMT_BLOCK,
    STMT_BREAK,
    STMT_CONTINUE
} StmtKind;

typedef struct Stmt {
    StmtKind kind;
    int line;
    char name[64];
    char type_name[64];
    int array_len;
    int var_size;
    long case_val;
    Expr *expr;
    char text[256];
    struct Stmt *then_branch;
    struct Stmt *else_branch;
    struct Stmt *body;
    struct Stmt *next;
} Stmt;

typedef struct {
    char name[64];
    int offset;
    int size;
} StructField;

typedef struct {
    char name[64];
    int is_union;
    int size;
    StructField fields[MAX_FIELDS];
    int field_count;
} StructDef;

typedef struct {
    char alias[64];
    char target[64];
    int size;
} TypeDef;

typedef struct {
    char name[64];
    long value;
} EnumConst;

typedef struct Func {
    char name[64];
    char params[MAX_ARGS][64];
    char param_types[MAX_ARGS][64];
    int param_count;
    int is_static;
    Stmt *body;
    struct Func *next;
} Func;

Expr *new_expr_num(long v, int line);
Expr *new_expr_var(const char *name, int line);
Expr *new_expr_call(const char *name, int line);
Expr *new_expr_binop(int op, Expr *l, Expr *r, int line);
Expr *new_expr_assign(const char *name, Expr *val, int line);
Expr *new_expr_deref(Expr *ptr, int line);
Expr *new_expr_addr(const char *name, int line);
Expr *new_expr_deref_assign(Expr *ptr, Expr *val, int line);
Expr *new_expr_str(const char *s, int line);
Expr *new_expr_member(const char *var, int field_off, int is_ptr, int line);
Expr *new_expr_member_assign(const char *var, int field_off, int is_ptr, Expr *val, int line);
Stmt *new_stmt(StmtKind kind, int line);
Func *new_func(const char *name, Stmt *body);

/* Type & enum registry shared between parser and codegen */
void type_registry_reset(void);
int  register_struct(const StructDef *sd);
const StructDef *find_struct(const char *name);
int  find_struct_field_off(const char *struct_name, const char *field_name, int *out_off);
void register_typedef(const char *alias, const char *target, int size);
const TypeDef *find_typedef(const char *alias);
void register_enum(const char *name, long value);
int  find_enum(const char *name, long *out_val);
int  resolve_type_size(const char *type_name);

#endif
