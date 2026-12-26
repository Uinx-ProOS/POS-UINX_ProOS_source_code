#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "pcc.h"
#include "ast.h"

static StructDef g_structs[MAX_STRUCTS];
static int g_struct_count = 0;

static TypeDef g_typedefs[MAX_TYPEDEFS];
static int g_typedef_count = 0;

static EnumConst g_enums[MAX_ENUMS];
static int g_enum_count = 0;

static void copy64(char dst[64], const char *src) {
    snprintf(dst, 64, "%.63s", src ? src : "");
}

void type_registry_reset(void) {
    g_struct_count = 0;
    g_typedef_count = 0;
    g_enum_count = 0;
}

int register_struct(const StructDef *sd) {
    for (int i = 0; i < g_struct_count; i++) {
        if (strcmp(g_structs[i].name, sd->name) == 0) {
            g_structs[i] = *sd;
            return i;
        }
    }
    if (g_struct_count >= MAX_STRUCTS) die(0, "too many struct/union definitions");
    g_structs[g_struct_count] = *sd;
    return g_struct_count++;
}

const StructDef *find_struct(const char *name) {
    for (int i = g_struct_count - 1; i >= 0; i--) {
        if (strcmp(g_structs[i].name, name) == 0) return &g_structs[i];
    }
    return NULL;
}

int find_struct_field_off(const char *struct_name, const char *field_name, int *out_off) {
    if (!struct_name || !struct_name[0]) return 0;
    const TypeDef *td = find_typedef(struct_name);
    if (td && td->target[0]) struct_name = td->target;
    const StructDef *sd = find_struct(struct_name);
    if (!sd) return 0;
    for (int i = 0; i < sd->field_count; i++) {
        if (strcmp(sd->fields[i].name, field_name) == 0) {
            if (out_off) *out_off = sd->fields[i].offset;
            return 1;
        }
    }
    return 0;
}

void register_typedef(const char *alias, const char *target, int size) {
    for (int i = 0; i < g_typedef_count; i++) {
        if (strcmp(g_typedefs[i].alias, alias) == 0) {
            copy64(g_typedefs[i].target, target);
            g_typedefs[i].size = size;
            return;
        }
    }
    if (g_typedef_count >= MAX_TYPEDEFS) die(0, "too many typedef declarations");
    copy64(g_typedefs[g_typedef_count].alias, alias);
    copy64(g_typedefs[g_typedef_count].target, target);
    g_typedefs[g_typedef_count].size = size;
    g_typedef_count++;
}

const TypeDef *find_typedef(const char *alias) {
    for (int i = g_typedef_count - 1; i >= 0; i--) {
        if (strcmp(g_typedefs[i].alias, alias) == 0) return &g_typedefs[i];
    }
    return NULL;
}

void register_enum(const char *name, long value) {
    for (int i = 0; i < g_enum_count; i++) {
        if (strcmp(g_enums[i].name, name) == 0) {
            g_enums[i].value = value;
            return;
        }
    }
    if (g_enum_count >= MAX_ENUMS) die(0, "too many enum constants");
    copy64(g_enums[g_enum_count].name, name);
    g_enums[g_enum_count].value = value;
    g_enum_count++;
}

int find_enum(const char *name, long *out_val) {
    for (int i = g_enum_count - 1; i >= 0; i--) {
        if (strcmp(g_enums[i].name, name) == 0) {
            if (out_val) *out_val = g_enums[i].value;
            return 1;
        }
    }
    return 0;
}

int resolve_type_size(const char *type_name) {
    if (!type_name || !type_name[0]) return 8;
    const TypeDef *td = find_typedef(type_name);
    if (td && td->size > 0) return td->size;
    const StructDef *sd = find_struct(type_name);
    if (sd && sd->size > 0) return sd->size;
    if (strcmp(type_name, "char") == 0) return 1;
    if (strcmp(type_name, "short") == 0) return 2;
    if (strcmp(type_name, "int") == 0) return 4;
    return 8;
}

Expr *new_expr_num(long v, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_NUM; e->num = v; e->line = line;
    return e;
}

Expr *new_expr_var(const char *name, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_VAR; e->line = line;
    copy64(e->name, name);
    return e;
}

Expr *new_expr_call(const char *name, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_CALL; e->line = line;
    copy64(e->name, name);
    return e;
}

Expr *new_expr_binop(int op, Expr *l, Expr *r, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_BINOP; e->op = op; e->left = l; e->right = r; e->line = line;
    return e;
}

Expr *new_expr_assign(const char *name, Expr *val, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_ASSIGN; e->right = val; e->line = line;
    copy64(e->name, name);
    return e;
}

Expr *new_expr_str(const char *s, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_STR;
    e->line = line;
    snprintf(e->str, sizeof(e->str), "%.127s", s ? s : "");
    return e;
}

Expr *new_expr_deref(Expr *ptr, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_DEREF; e->left = ptr; e->line = line;
    return e;
}

Expr *new_expr_addr(const char *name, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_ADDR; e->line = line;
    copy64(e->name, name);
    return e;
}

Expr *new_expr_deref_assign(Expr *ptr, Expr *val, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_DEREF_ASSIGN; e->left = ptr; e->right = val; e->line = line;
    return e;
}

Expr *new_expr_member(const char *var, int field_off, int is_ptr, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_MEMBER; e->line = line;
    copy64(e->name, var);
    e->field_off = field_off;
    e->is_ptr_member = is_ptr;
    return e;
}

Expr *new_expr_member_assign(const char *var, int field_off, int is_ptr, Expr *val, int line) {
    Expr *e = (Expr *)calloc(1, sizeof(Expr));
    if (!e) die(line, "out of memory");
    e->kind = EXPR_MEMBER_ASSIGN; e->line = line;
    copy64(e->name, var);
    e->field_off = field_off;
    e->is_ptr_member = is_ptr;
    e->right = val;
    return e;
}

Stmt *new_stmt(StmtKind kind, int line) {
    Stmt *s = (Stmt *)calloc(1, sizeof(Stmt));
    if (!s) die(line, "out of memory");
    s->kind = kind; s->line = line;
    return s;
}

Func *new_func(const char *name, Stmt *body) {
    Func *f = (Func *)calloc(1, sizeof(Func));
    if (!f) die(0, "out of memory");
    copy64(f->name, name);
    f->body = body;
    return f;
}
