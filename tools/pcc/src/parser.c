/*
 * pcc parser - supports typedef, struct, union, enum, switch/case/default,
 * do-while, for, member access (. and ->), sizeof, prototypes.
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include <stdio.h>
#include <string.h>
#include "pcc.h"
#include "lexer.h"
#include "parser.h"

static Token cur;
static int anon_id = 0;

typedef struct {
    char var_name[64];
    char type_name[64];
} VarType;

static VarType g_vtypes[MAX_VARS];
static int g_vtype_count = 0;

static void copy64(char dst[64], const char *src) {
    snprintf(dst, 64, "%.63s", src ? src : "");
}

static void record_var_type(const char *var_name, const char *type_name) {
    if (g_vtype_count >= MAX_VARS) return;
    copy64(g_vtypes[g_vtype_count].var_name, var_name);
    copy64(g_vtypes[g_vtype_count].type_name, type_name);
    g_vtype_count++;
}

static const char *lookup_var_type(const char *var_name) {
    for (int i = g_vtype_count - 1; i >= 0; i--) {
        if (strcmp(g_vtypes[i].var_name, var_name) == 0) return g_vtypes[i].type_name;
    }
    return NULL;
}

static void advance(void) { cur = lex_next(); }

static void expect(TokenKind k, const char *msg) {
    if (cur.kind != k) die(cur.line, msg);
    advance();
}

static int is_type_start(void) {
    switch (cur.kind) {
        case TOK_INT_KW:
        case TOK_CHAR_KW:
        case TOK_SHORT_KW:
        case TOK_LONG_KW:
        case TOK_VOID_KW:
        case TOK_UNSIGNED_KW:
        case TOK_SIGNED_KW:
        case TOK_CONST_KW:
        case TOK_STRUCT_KW:
        case TOK_UNION_KW:
        case TOK_ENUM_KW:
            return 1;
        case TOK_IDENT:
            return find_typedef(cur.text) != NULL;
        default:
            return 0;
    }
}

static void parse_enum_body(const char *tag_opt) {
    char name[64];
    if (tag_opt && tag_opt[0]) copy64(name, tag_opt);
    else snprintf(name, sizeof(name), "__anon_enum_%d", anon_id++);
    expect(TOK_LBRACE, "expected '{' in enum");
    long val = 0;
    while (cur.kind != TOK_RBRACE && cur.kind != TOK_EOF) {
        if (cur.kind != TOK_IDENT) die(cur.line, "expected enum constant name");
        char cname[64];
        copy64(cname, cur.text);
        advance();
        if (cur.kind == TOK_EQ) {
            advance();
            int neg = 0;
            if (cur.kind == TOK_MINUS) { neg = 1; advance(); }
            if (cur.kind == TOK_NUM) { val = neg ? -cur.num : cur.num; advance(); }
            else if (cur.kind == TOK_IDENT && find_enum(cur.text, &val)) { if (neg) val = -val; advance(); }
            else die(cur.line, "expected constant expression in enum");
        }
        register_enum(cname, val);
        val++;
        if (cur.kind == TOK_COMMA) { advance(); continue; }
        break;
    }
    expect(TOK_RBRACE, "expected '}' after enum");
    (void)name;
}

static int parse_type_spec(char out_type[64], int *out_is_ptr);

static void parse_struct_or_union_def(int is_union, char out_name[64]) {
    if (cur.kind == TOK_IDENT) {
        copy64(out_name, cur.text);
        advance();
    } else {
        snprintf(out_name, 64, "__anon_%s_%d", is_union ? "union" : "struct", anon_id++);
    }
    if (cur.kind != TOK_LBRACE) return;

    StructDef sd;
    memset(&sd, 0, sizeof(sd));
    copy64(sd.name, out_name);
    sd.is_union = is_union;

    expect(TOK_LBRACE, "expected '{' in struct/union");
    int off = 0, max_sz = 0;
    while (cur.kind != TOK_RBRACE && cur.kind != TOK_EOF) {
        char ftype[64];
        int fptr = 0;
        if (!parse_type_spec(ftype, &fptr)) die(cur.line, "expected field type in struct/union");
        if (cur.kind != TOK_IDENT) die(cur.line, "expected field name in struct/union");
        char fname[64];
        copy64(fname, cur.text);
        advance();
        int arr = 1;
        if (cur.kind == TOK_LBRACKET) {
            advance();
            if (cur.kind == TOK_NUM && cur.num > 0) arr = (int)cur.num;
            else die(cur.line, "invalid field array size");
            advance();
            expect(TOK_RBRACKET, "expected ']'");
        }
        expect(TOK_SEMI, "expected ';' after struct/union field");
        int fsz = (fptr ? 8 : resolve_type_size(ftype)) * arr;
        if (sd.field_count >= MAX_FIELDS) die(cur.line, "too many struct/union fields");
        StructField *f = &sd.fields[sd.field_count++];
        copy64(f->name, fname);
        f->size = fsz;
        if (is_union) {
            f->offset = 0;
            if (fsz > max_sz) max_sz = fsz;
        } else {
            f->offset = off;
            off += fsz;
        }
    }
    expect(TOK_RBRACE, "expected '}' after struct/union");
    sd.size = is_union ? max_sz : off;
    if (sd.size == 0) sd.size = 8;
    register_struct(&sd);
}

static int parse_type_spec(char out_type[64], int *out_is_ptr) {
    out_type[0] = '\0';
    if (out_is_ptr) *out_is_ptr = 0;
    int seen = 0;
    while (cur.kind == TOK_CONST_KW || cur.kind == TOK_UNSIGNED_KW || cur.kind == TOK_SIGNED_KW) {
        seen = 1;
        advance();
    }
    if (cur.kind == TOK_STRUCT_KW || cur.kind == TOK_UNION_KW) {
        int is_u = (cur.kind == TOK_UNION_KW);
        advance();
        parse_struct_or_union_def(is_u, out_type);
        seen = 1;
    } else if (cur.kind == TOK_ENUM_KW) {
        advance();
        char ename[64] = "";
        if (cur.kind == TOK_IDENT) { copy64(ename, cur.text); advance(); }
        if (cur.kind == TOK_LBRACE) parse_enum_body(ename);
        copy64(out_type, "int");
        seen = 1;
    } else if (cur.kind == TOK_INT_KW || cur.kind == TOK_CHAR_KW ||
               cur.kind == TOK_SHORT_KW || cur.kind == TOK_LONG_KW ||
               cur.kind == TOK_VOID_KW) {
        copy64(out_type, cur.text);
        advance();
        seen = 1;
        while (cur.kind == TOK_INT_KW || cur.kind == TOK_LONG_KW) advance();
    } else if (cur.kind == TOK_IDENT && find_typedef(cur.text)) {
        copy64(out_type, cur.text);
        advance();
        seen = 1;
    }
    while (cur.kind == TOK_STAR) {
        if (out_is_ptr) *out_is_ptr = 1;
        advance();
    }
    return seen;
}

static Expr *parse_expr(void);

static Expr *parse_primary(void) {
    if (cur.kind == TOK_SIZEOF_KW) {
        int line = cur.line;
        advance();
        expect(TOK_LPAREN, "expected '(' after sizeof");
        int sz = 8;
        if (is_type_start()) {
            char tname[64];
            int is_ptr = 0;
            parse_type_spec(tname, &is_ptr);
            sz = is_ptr ? 8 : resolve_type_size(tname);
        } else {
            Expr *tmp = parse_expr();
            if (tmp->kind == EXPR_VAR) {
                const char *vt = lookup_var_type(tmp->name);
                if (vt) sz = resolve_type_size(vt);
            }
        }
        expect(TOK_RPAREN, "expected ')' after sizeof");
        return new_expr_num(sz, line);
    }
    if (cur.kind == TOK_MINUS) {
        int line = cur.line; advance();
        return new_expr_binop('-', new_expr_num(0, line), parse_primary(), line);
    }
    if (cur.kind == TOK_TILDE) {
        int line = cur.line; advance();
        return new_expr_binop('^', parse_primary(), new_expr_num(-1, line), line);
    }
    if (cur.kind == TOK_BANG) {
        int line = cur.line; advance();
        return new_expr_binop('E', parse_primary(), new_expr_num(0, line), line);
    }
    if (cur.kind == TOK_STR) {
        Expr *s = new_expr_str(cur.text, cur.line); advance();
        return s;
    }
    if (cur.kind == TOK_STAR) {
        int line = cur.line; advance();
        Expr *ptr = parse_primary();
        if (cur.kind == TOK_EQ) {
            advance();
            return new_expr_deref_assign(ptr, parse_expr(), line);
        }
        return new_expr_deref(ptr, line);
    }
    if (cur.kind == TOK_AMP) {
        int line = cur.line; advance();
        if (cur.kind != TOK_IDENT) die(line, "expected variable name after '&'");
        char vname[64];
        copy64(vname, cur.text);
        advance();
        return new_expr_addr(vname, line);
    }
    if (cur.kind == TOK_NUM) {
        long v = cur.num; int line = cur.line; advance();
        return new_expr_num(v, line);
    }
    if (cur.kind == TOK_IDENT) {
        char name[64]; int line = cur.line;
        copy64(name, cur.text);
        advance();
        long eval = 0;
        if (cur.kind != TOK_LPAREN && find_enum(name, &eval)) {
            return new_expr_num(eval, line);
        }
        if (cur.kind == TOK_LPAREN) {
            Expr *c = new_expr_call(name, line);
            advance();
            if (cur.kind != TOK_RPAREN) {
                for (;;) {
                    if (c->arg_count >= MAX_ARGS) die(line, "too many call arguments");
                    c->args[c->arg_count++] = parse_expr();
                    if (cur.kind == TOK_COMMA) { advance(); continue; }
                    break;
                }
            }
            expect(TOK_RPAREN, "expected ')' after function call");
            return c;
        }
        if (cur.kind == TOK_DOT || cur.kind == TOK_ARROW) {
            int is_ptr = (cur.kind == TOK_ARROW);
            advance();
            if (cur.kind != TOK_IDENT) die(cur.line, "expected field name after '.' or '->'");
            char fname[64];
            copy64(fname, cur.text);
            advance();
            int foff = 0;
            const char *vt = lookup_var_type(name);
            if (!find_struct_field_off(vt, fname, &foff)) {
                die(line, "unknown struct/union field");
            }
            if (cur.kind == TOK_EQ) {
                advance();
                return new_expr_member_assign(name, foff, is_ptr, parse_expr(), line);
            }
            if (cur.kind == TOK_PLUSEQ) {
                advance();
                return new_expr_member_assign(name, foff, is_ptr,
                    new_expr_binop('+', new_expr_member(name, foff, is_ptr, line), parse_expr(), line), line);
            }
            if (cur.kind == TOK_MINUSEQ) {
                advance();
                return new_expr_member_assign(name, foff, is_ptr,
                    new_expr_binop('-', new_expr_member(name, foff, is_ptr, line), parse_expr(), line), line);
            }
            return new_expr_member(name, foff, is_ptr, line);
        }
        if (cur.kind == TOK_LBRACKET) {
            advance();
            Expr *idx = parse_expr();
            expect(TOK_RBRACKET, "expected ']'");
            Expr *addr = new_expr_binop('+', new_expr_addr(name, line),
                                        new_expr_binop('*', idx, new_expr_num(8, line), line), line);
            if (cur.kind == TOK_EQ) { advance(); return new_expr_deref_assign(addr, parse_expr(), line); }
            return new_expr_deref(addr, line);
        }
        if (cur.kind == TOK_PLUSPLUS)   { advance(); return new_expr_assign(name, new_expr_binop('+', new_expr_var(name, line), new_expr_num(1, line), line), line); }
        if (cur.kind == TOK_MINUSMINUS) { advance(); return new_expr_assign(name, new_expr_binop('-', new_expr_var(name, line), new_expr_num(1, line), line), line); }
        if (cur.kind == TOK_PLUSEQ)     { advance(); return new_expr_assign(name, new_expr_binop('+', new_expr_var(name, line), parse_expr(), line), line); }
        if (cur.kind == TOK_MINUSEQ)    { advance(); return new_expr_assign(name, new_expr_binop('-', new_expr_var(name, line), parse_expr(), line), line); }
        if (cur.kind == TOK_EQ)         { advance(); return new_expr_assign(name, parse_expr(), line); }
        return new_expr_var(name, line);
    }
    if (cur.kind == TOK_LPAREN) {
        advance();
        if (is_type_start()) {
            char cast_type[64];
            int cast_ptr = 0;
            parse_type_spec(cast_type, &cast_ptr);
            expect(TOK_RPAREN, "expected ')' after cast type");
            return parse_primary();
        }
        Expr *e = parse_expr();
        expect(TOK_RPAREN, "expected ')'");
        return e;
    }
    die(cur.line, "expected expression");
    return NULL;
}

static Expr *parse_mul(void) {
    Expr *l = parse_primary();
    while (cur.kind == TOK_STAR || cur.kind == TOK_SLASH || cur.kind == TOK_PERCENT) {
        int op = (cur.kind == TOK_STAR) ? '*' : ((cur.kind == TOK_SLASH) ? '/' : '%');
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_primary(), line);
    }
    return l;
}

static Expr *parse_add(void) {
    Expr *l = parse_mul();
    while (cur.kind == TOK_PLUS || cur.kind == TOK_MINUS) {
        int op = (cur.kind == TOK_PLUS) ? '+' : '-';
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_mul(), line);
    }
    return l;
}

static Expr *parse_shift(void) {
    Expr *l = parse_add();
    while (cur.kind == TOK_SHL || cur.kind == TOK_SHR) {
        int op = (cur.kind == TOK_SHL) ? 'l' : 'r';
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_add(), line);
    }
    return l;
}

static Expr *parse_rel(void) {
    Expr *l = parse_shift();
    while (cur.kind == TOK_LT || cur.kind == TOK_LE || cur.kind == TOK_GT || cur.kind == TOK_GE ||
           cur.kind == TOK_EQEQ || cur.kind == TOK_NEQ) {
        int op = 'E';
        if (cur.kind == TOK_NEQ) op = 'N';
        else if (cur.kind == TOK_LT) op = '<';
        else if (cur.kind == TOK_LE) op = 'L';
        else if (cur.kind == TOK_GT) op = '>';
        else if (cur.kind == TOK_GE) op = 'G';
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_shift(), line);
    }
    return l;
}

static Expr *parse_bit(void) {
    Expr *l = parse_rel();
    while (cur.kind == TOK_AMP || cur.kind == TOK_PIPE || cur.kind == TOK_CARET) {
        int op = (cur.kind == TOK_AMP) ? '&' : ((cur.kind == TOK_PIPE) ? '|' : '^');
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_rel(), line);
    }
    return l;
}

static Expr *parse_expr(void) {
    Expr *l = parse_bit();
    while (cur.kind == TOK_AMPAMP || cur.kind == TOK_PIPEPIPE) {
        int op = (cur.kind == TOK_AMPAMP) ? 'A' : 'O';
        int line = cur.line; advance();
        l = new_expr_binop(op, l, parse_bit(), line);
    }
    return l;
}

static Stmt *parse_stmt(void);

static Stmt *parse_block(void) {
    int line = cur.line;
    expect(TOK_LBRACE, "expected '{'");
    Stmt *head = NULL, *tail = NULL;
    while (cur.kind != TOK_RBRACE && cur.kind != TOK_EOF) {
        Stmt *s = parse_stmt();
        if (!head) head = tail = s;
        else { tail->next = s; tail = s; }
    }
    expect(TOK_RBRACE, "expected '}'");
    Stmt *blk = new_stmt(STMT_BLOCK, line);
    blk->body = head;
    return blk;
}

static Stmt *parse_var_decl(void) {
    int line = cur.line;
    char tname[64];
    int is_ptr = 0;
    parse_type_spec(tname, &is_ptr);
    if (cur.kind != TOK_IDENT) die(cur.line, "expected variable name");
    Stmt *s = new_stmt(STMT_VAR, line);
    copy64(s->name, cur.text);
    copy64(s->type_name, tname);
    s->var_size = is_ptr ? 8 : resolve_type_size(tname);
    if (s->var_size < 8) s->var_size = 8;
    record_var_type(s->name, tname);
    advance();
    if (cur.kind == TOK_LBRACKET) {
        advance();
        if (cur.kind != TOK_NUM || cur.num <= 0) die(line, "array size must be positive integer");
        s->array_len = (int)cur.num;
        advance();
        expect(TOK_RBRACKET, "expected ']'");
    }
    if (cur.kind == TOK_EQ) { advance(); s->expr = parse_expr(); }
    expect(TOK_SEMI, "expected ';' after variable declaration");
    return s;
}

static Stmt *parse_simple_init(void) {
    if (cur.kind == TOK_SEMI) { advance(); return NULL; }
    if (is_type_start()) return parse_var_decl();
    Stmt *s = new_stmt(STMT_EXPR, cur.line);
    s->expr = parse_expr();
    expect(TOK_SEMI, "expected ';'");
    return s;
}

static Stmt *parse_stmt(void) {
    if (cur.kind == TOK_LBRACE) return parse_block();
    if (cur.kind == TOK_SEMI) { advance(); return new_stmt(STMT_BLOCK, cur.line); }
    if (is_type_start()) return parse_var_decl();

    if (cur.kind == TOK_CASE_KW) {
        int line = cur.line; advance();
        long cval = 0;
        int neg = 0;
        if (cur.kind == TOK_MINUS) { neg = 1; advance(); }
        if (cur.kind == TOK_NUM) { cval = neg ? -cur.num : cur.num; advance(); }
        else if (cur.kind == TOK_IDENT && find_enum(cur.text, &cval)) { if (neg) cval = -cval; advance(); }
        else die(line, "expected constant in case label");
        expect(TOK_COLON, "expected ':' after case value");
        Stmt *s = new_stmt(STMT_CASE, line);
        s->case_val = cval;
        return s;
    }
    if (cur.kind == TOK_DEFAULT_KW) {
        int line = cur.line; advance();
        expect(TOK_COLON, "expected ':' after default");
        return new_stmt(STMT_DEFAULT, line);
    }
    if (cur.kind == TOK_SWITCH_KW) {
        int line = cur.line; advance();
        expect(TOK_LPAREN, "expected '(' after switch");
        Stmt *s = new_stmt(STMT_SWITCH, line);
        s->expr = parse_expr();
        expect(TOK_RPAREN, "expected ')' after switch expression");
        s->body = parse_block();
        return s;
    }
    if (cur.kind == TOK_BREAK_KW) {
        int line = cur.line; advance(); expect(TOK_SEMI, "expected ';' after break");
        return new_stmt(STMT_BREAK, line);
    }
    if (cur.kind == TOK_CONTINUE_KW) {
        int line = cur.line; advance(); expect(TOK_SEMI, "expected ';' after continue");
        return new_stmt(STMT_CONTINUE, line);
    }
    if (cur.kind == TOK_RETURN_KW) {
        int line = cur.line; advance();
        Stmt *s = new_stmt(STMT_RETURN, line);
        if (cur.kind != TOK_SEMI) s->expr = parse_expr();
        expect(TOK_SEMI, "expected ';' after return");
        return s;
    }
    if (cur.kind == TOK_ASM_KW) {
        int line = cur.line; advance();
        expect(TOK_LPAREN, "expected '(' after asm");
        if (cur.kind != TOK_STR) die(cur.line, "expected string literal in asm()");
        Stmt *s = new_stmt(STMT_ASM, line);
        snprintf(s->text, sizeof(s->text), "%.255s", cur.text);
        advance();
        expect(TOK_RPAREN, "expected ')' after asm string");
        expect(TOK_SEMI, "expected ';' after asm()");
        return s;
    }
    if (cur.kind == TOK_IF_KW) {
        int line = cur.line; advance();
        expect(TOK_LPAREN, "expected '(' after if");
        Stmt *s = new_stmt(STMT_IF, line);
        s->expr = parse_expr();
        expect(TOK_RPAREN, "expected ')' after if condition");
        s->then_branch = parse_stmt();
        if (cur.kind == TOK_ELSE_KW) { advance(); s->else_branch = parse_stmt(); }
        return s;
    }
    if (cur.kind == TOK_WHILE_KW) {
        int line = cur.line; advance();
        expect(TOK_LPAREN, "expected '(' after while");
        Stmt *s = new_stmt(STMT_WHILE, line);
        s->expr = parse_expr();
        expect(TOK_RPAREN, "expected ')' after while condition");
        s->then_branch = parse_stmt();
        return s;
    }
    if (cur.kind == TOK_DO_KW) {
        int line = cur.line; advance();
        Stmt *s = new_stmt(STMT_DOWHILE, line);
        s->then_branch = parse_stmt();
        expect(TOK_WHILE_KW, "expected 'while' after do body");
        expect(TOK_LPAREN, "expected '(' after while");
        s->expr = parse_expr();
        expect(TOK_RPAREN, "expected ')' after do-while condition");
        expect(TOK_SEMI, "expected ';' after do-while");
        return s;
    }
    if (cur.kind == TOK_FOR_KW) {
        int line = cur.line; advance();
        expect(TOK_LPAREN, "expected '(' after for");
        Stmt *init = parse_simple_init();
        Expr *cond = (cur.kind != TOK_SEMI) ? parse_expr() : new_expr_num(1, line);
        expect(TOK_SEMI, "expected ';' after for condition");
        Stmt *step = NULL;
        if (cur.kind != TOK_RPAREN) {
            step = new_stmt(STMT_EXPR, cur.line);
            step->expr = parse_expr();
        }
        expect(TOK_RPAREN, "expected ')' after for clauses");
        Stmt *body = parse_stmt();

        Stmt *loop_body = new_stmt(STMT_BLOCK, line);
        loop_body->body = body;
        if (step) body->next = step;

        Stmt *wh = new_stmt(STMT_WHILE, line);
        wh->expr = cond;
        wh->then_branch = loop_body;

        if (!init) return wh;
        Stmt *outer = new_stmt(STMT_BLOCK, line);
        outer->body = init;
        init->next = wh;
        return outer;
    }
    Stmt *s = new_stmt(STMT_EXPR, cur.line);
    s->expr = parse_expr();
    expect(TOK_SEMI, "expected ';'");
    return s;
}

static Func *parse_top_level(void) {
    int is_static = 0;
    if (cur.kind == TOK_TYPEDEF_KW) {
        advance();
        char tname[64];
        int is_ptr = 0;
        if (!parse_type_spec(tname, &is_ptr)) die(cur.line, "expected type in typedef");
        if (cur.kind != TOK_IDENT) die(cur.line, "expected alias name in typedef");
        char alias[64];
        copy64(alias, cur.text);
        advance();
        expect(TOK_SEMI, "expected ';' after typedef");
        register_typedef(alias, tname, is_ptr ? 8 : resolve_type_size(tname));
        return NULL;
    }
    if ((cur.kind == TOK_STRUCT_KW || cur.kind == TOK_UNION_KW || cur.kind == TOK_ENUM_KW)) {
        TokenKind tk = cur.kind;
        advance();
        char tname[64] = "";
        if (tk == TOK_ENUM_KW) {
            if (cur.kind == TOK_IDENT) { copy64(tname, cur.text); advance(); }
            if (cur.kind == TOK_LBRACE) parse_enum_body(tname);
            if (cur.kind == TOK_SEMI) { advance(); return NULL; }
        } else {
            parse_struct_or_union_def(tk == TOK_UNION_KW, tname);
            if (cur.kind == TOK_SEMI) { advance(); return NULL; }
        }
        while (cur.kind == TOK_STAR) advance();
        if (cur.kind != TOK_IDENT) die(cur.line, "expected name after struct/union/enum");
        goto have_func_name;
    }

    while (cur.kind == TOK_STATIC_KW || cur.kind == TOK_EXTERN_KW) {
        if (cur.kind == TOK_STATIC_KW) is_static = 1;
        advance();
    }
    char rtype[64];
    int rptr = 0;
    if (!parse_type_spec(rtype, &rptr)) {
        die(cur.line, "expected top-level declaration or function definition");
    }
    if (cur.kind != TOK_IDENT) die(cur.line, "expected function name");

have_func_name:;
    char name[64];
    copy64(name, cur.text);
    advance();

    if (cur.kind == TOK_SEMI) { advance(); return NULL; }
    expect(TOK_LPAREN, "expected '('");

    g_vtype_count = 0;
    Func *f = new_func(name, NULL);
    f->is_static = is_static;

    if (cur.kind != TOK_RPAREN) {
        for (;;) {
            char ptype[64];
            int pptr = 0;
            if (!parse_type_spec(ptype, &pptr)) die(cur.line, "expected parameter type");
            if (strcmp(ptype, "void") == 0 && pptr == 0 && cur.kind == TOK_RPAREN && f->param_count == 0) {
                break;
            }
            if (cur.kind == TOK_COMMA || cur.kind == TOK_RPAREN) {
                /* Allow unnamed parameter in prototypes (e.g. int foo(int, const char *)) */
                char tmp_name[64];
                snprintf(tmp_name, sizeof(tmp_name), "_p%d", f->param_count);
                if (f->param_count >= MAX_ARGS) die(cur.line, "too many parameters");
                copy64(f->params[f->param_count], tmp_name);
                copy64(f->param_types[f->param_count], ptype);
                record_var_type(f->params[f->param_count], ptype);
                f->param_count++;
                if (cur.kind == TOK_COMMA) { advance(); continue; }
                break;
            }
            if (cur.kind != TOK_IDENT) die(cur.line, "expected parameter name");
            if (f->param_count >= MAX_ARGS) die(cur.line, "too many parameters");
            copy64(f->params[f->param_count], cur.text);
            copy64(f->param_types[f->param_count], ptype);
            record_var_type(f->params[f->param_count], ptype);
            f->param_count++;
            advance();
            if (cur.kind == TOK_COMMA) { advance(); continue; }
            break;
        }
    }
    expect(TOK_RPAREN, "expected ')'");
    if (cur.kind == TOK_SEMI) {
        advance();
        return NULL; /* function prototype */
    }
    f->body = parse_block();
    return f;
}

Func *parse_program(const char *src) {
    type_registry_reset();
    lex_init(src);
    advance();
    Func *head = NULL, *tail = NULL;
    while (cur.kind != TOK_EOF) {
        Func *f = parse_top_level();
        if (!f) continue;
        if (!head) head = tail = f;
        else { tail->next = f; tail = f; }
    }
    return head;
}
