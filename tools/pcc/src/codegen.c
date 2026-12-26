/*
 * pcc codegen - x86-64/32/16 NASM-style emitter with struct/union member,
 * switch/case/default, do-while, bitwise/logical ops, and -c object mode.
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include <stdio.h>
#include <string.h>
#include "pcc.h"
#include "codegen.h"

typedef struct {
    char name[64];
    int offset;
} Var;

static Var vars[MAX_VARS];
static int var_count = 0;
static int local_bytes = 0;
static int label_id = 0;
static char str_pool[64][128];
static int str_count = 0;
static int loop_top[16], loop_end[16], loop_sp = 0;
static int cg_bits = 64;
static int cg_compile_only = 0;

void codegen_set_compile_only(int compile_only) { cg_compile_only = compile_only; }

static const char *reg_ax(void) { return cg_bits == 64 ? "rax" : "eax"; }
static const char *reg_bx(void) { return cg_bits == 64 ? "rbx" : "ebx"; }
static const char *reg_cx(void) { return cg_bits == 64 ? "rcx" : "ecx"; }
static const char *reg_dx(void) { return cg_bits == 64 ? "rdx" : "edx"; }
static const char *reg_bp(void) { return cg_bits == 64 ? "rbp" : "ebp"; }
static const char *reg_sp(void) { return cg_bits == 64 ? "rsp" : "esp"; }
static int slot_size(void)      { return cg_bits == 64 ? 8 : 4; }

static void add_var(const char *name, int offset) {
    if (var_count >= MAX_VARS) die(0, "too many local variables");
    snprintf(vars[var_count].name, sizeof(vars[var_count].name), "%.63s", name);
    vars[var_count].offset = offset;
    var_count++;
}

static int find_var(const char *name, int line) {
    for (int i = var_count - 1; i >= 0; i--) {
        if (strcmp(vars[i].name, name) == 0) return vars[i].offset;
    }
    die(line, "undefined variable");
    return 0;
}

static void collect_locals(Stmt *s) {
    if (!s) return;
    if (s->kind == STMT_VAR) {
        int unit = (s->var_size > 0) ? s->var_size : slot_size();
        int sz = (s->array_len > 0) ? (s->array_len * slot_size()) : unit;
        if (cg_bits == 64 && (sz % 8) != 0) sz += 8 - (sz % 8);
        local_bytes += sz;
        add_var(s->name, -local_bytes);
    } else if (s->kind == STMT_BLOCK || s->kind == STMT_SWITCH) {
        for (Stmt *c = s->body; c; c = c->next) collect_locals(c);
    } else if (s->kind == STMT_IF) {
        collect_locals(s->then_branch);
        collect_locals(s->else_branch);
    } else if (s->kind == STMT_WHILE || s->kind == STMT_DOWHILE) {
        collect_locals(s->then_branch);
    }
}

static int ends_with_return(Stmt *s) {
    if (!s) return 0;
    if (s->kind == STMT_RETURN) return 1;
    if (s->kind == STMT_BLOCK) {
        Stmt *last = NULL;
        for (Stmt *c = s->body; c; c = c->next) last = c;
        return ends_with_return(last);
    }
    return 0;
}

static void emit_epilogue(FILE *out) {
    fprintf(out, "    mov %s, %s\n", reg_sp(), reg_bp());
    fprintf(out, "    pop %s\n", reg_bp());
    fprintf(out, "    ret\n");
}

static void gen_expr(Expr *e, FILE *out) {
    const char *ax = reg_ax(), *bx = reg_bx(), *cx = reg_cx(), *dx = reg_dx();
    const char *bp = reg_bp(), *sp = reg_sp();
    int slot = slot_size();

    if (e->kind == EXPR_NUM) { fprintf(out, "    mov %s, %ld\n", ax, e->num); return; }
    if (e->kind == EXPR_STR) {
        int id = str_count++;
        if (id >= 64) die(e->line, "too many string literals");
        snprintf(str_pool[id], sizeof(str_pool[id]), "%.127s", e->str);
        fprintf(out, "    mov %s, .S%d\n", ax, id);
        return;
    }
    if (e->kind == EXPR_DEREF) {
        gen_expr(e->left, out);
        fprintf(out, "    mov %s, [%s]\n", ax, ax);
        return;
    }
    if (e->kind == EXPR_ADDR) {
        int off = find_var(e->name, e->line);
        fprintf(out, "    mov %s, %s\n", ax, bp);
        if (off >= 0) fprintf(out, "    mov %s, %d\n    add %s, %s\n", bx, off, ax, bx);
        else          fprintf(out, "    mov %s, %d\n    sub %s, %s\n", bx, -off, ax, bx);
        return;
    }
    if (e->kind == EXPR_MEMBER) {
        int off = find_var(e->name, e->line);
        if (e->is_ptr_member) {
            if (off >= 0) fprintf(out, "    mov %s, [%s+%d]\n", ax, bp, off);
            else          fprintf(out, "    mov %s, [%s%d]\n", ax, bp, off);
            if (e->field_off != 0) fprintf(out, "    add %s, %d\n", ax, e->field_off);
            fprintf(out, "    mov %s, [%s]\n", ax, ax);
        } else {
            int eff = off + e->field_off;
            if (eff >= 0) fprintf(out, "    mov %s, [%s+%d]\n", ax, bp, eff);
            else          fprintf(out, "    mov %s, [%s%d]\n", ax, bp, eff);
        }
        return;
    }
    if (e->kind == EXPR_MEMBER_ASSIGN) {
        gen_expr(e->right, out);
        int off = find_var(e->name, e->line);
        if (e->is_ptr_member) {
            if (off >= 0) fprintf(out, "    mov %s, [%s+%d]\n", bx, bp, off);
            else          fprintf(out, "    mov %s, [%s%d]\n", bx, bp, off);
            if (e->field_off != 0) fprintf(out, "    add %s, %d\n", bx, e->field_off);
            fprintf(out, "    mov [%s], %s\n", bx, ax);
        } else {
            int eff = off + e->field_off;
            if (eff >= 0) fprintf(out, "    mov [%s+%d], %s\n", bp, eff, ax);
            else          fprintf(out, "    mov [%s%d], %s\n", bp, eff, ax);
        }
        return;
    }
    if (e->kind == EXPR_DEREF_ASSIGN) {
        gen_expr(e->left, out);
        fprintf(out, "    push %s\n", ax);
        gen_expr(e->right, out);
        fprintf(out, "    pop %s\n    mov [%s], %s\n", bx, bx, ax);
        return;
    }
    if (e->kind == EXPR_VAR) {
        int off = find_var(e->name, e->line);
        if (off >= 0) fprintf(out, "    mov %s, [%s+%d]\n", ax, bp, off);
        else          fprintf(out, "    mov %s, [%s%d]\n", ax, bp, off);
        return;
    }
    if (e->kind == EXPR_ASSIGN) {
        gen_expr(e->right, out);
        int off = find_var(e->name, e->line);
        if (off >= 0) fprintf(out, "    mov [%s+%d], %s\n", bp, off, ax);
        else          fprintf(out, "    mov [%s%d], %s\n", bp, off, ax);
        return;
    }
    if (e->kind == EXPR_CALL) {
        for (int i = e->arg_count - 1; i >= 0; i--) {
            gen_expr(e->args[i], out);
            fprintf(out, "    push %s\n", ax);
        }
        fprintf(out, "    call %s\n", e->name);
        if (e->arg_count > 0) {
            fprintf(out, "    mov %s, %d\n", bx, e->arg_count * slot);
            fprintf(out, "    add %s, %s\n", sp, bx);
        }
        return;
    }
    if (e->kind == EXPR_BINOP) {
        if (e->op == 'A') {
            int lf = label_id++, le = label_id++;
            gen_expr(e->left, out);
            fprintf(out, "    test %s, %s\n    jz .L%d\n", ax, ax, lf);
            gen_expr(e->right, out);
            fprintf(out, "    test %s, %s\n    jz .L%d\n    mov %s, 1\n    jmp .L%d\n.L%d:\n    xor %s, %s\n.L%d:\n",
                    ax, ax, lf, ax, le, lf, ax, ax, le);
            return;
        }
        if (e->op == 'O') {
            int lt = label_id++, le = label_id++;
            gen_expr(e->left, out);
            fprintf(out, "    test %s, %s\n    jnz .L%d\n", ax, ax, lt);
            gen_expr(e->right, out);
            fprintf(out, "    test %s, %s\n    jnz .L%d\n    xor %s, %s\n    jmp .L%d\n.L%d:\n    mov %s, 1\n.L%d:\n",
                    ax, ax, lt, ax, ax, le, lt, ax, le);
            return;
        }
        gen_expr(e->left, out);
        fprintf(out, "    push %s\n", ax);
        gen_expr(e->right, out);
        fprintf(out, "    mov %s, %s\n", bx, ax);
        fprintf(out, "    pop %s\n", ax);
        if (e->op == '+')      fprintf(out, "    add %s, %s\n", ax, bx);
        else if (e->op == '-') fprintf(out, "    sub %s, %s\n", ax, bx);
        else if (e->op == '*') fprintf(out, "    imul %s, %s\n", ax, bx);
        else if (e->op == '/') fprintf(out, "    %s\n    idiv %s\n", cg_bits == 64 ? "cqo" : "cdq", bx);
        else if (e->op == '%') fprintf(out, "    %s\n    idiv %s\n    mov %s, %s\n", cg_bits == 64 ? "cqo" : "cdq", bx, ax, dx);
        else if (e->op == '&') fprintf(out, "    and %s, %s\n", ax, bx);
        else if (e->op == '|') fprintf(out, "    or %s, %s\n", ax, bx);
        else if (e->op == '^') fprintf(out, "    xor %s, %s\n", ax, bx);
        else if (e->op == 'l') fprintf(out, "    mov %s, %s\n    shl %s, cl\n", cx, bx, ax);
        else if (e->op == 'r') fprintf(out, "    mov %s, %s\n    shr %s, cl\n", cx, bx, ax);
        else {
            const char *jcc = "je";
            if (e->op == 'N')      jcc = "jne";
            else if (e->op == '<') jcc = "jl";
            else if (e->op == 'L') jcc = "jle";
            else if (e->op == '>') jcc = "jg";
            else if (e->op == 'G') jcc = "jge";
            int lt = label_id++, le = label_id++;
            fprintf(out, "    cmp %s, %s\n    %s .L%d\n    xor %s, %s\n    jmp .L%d\n.L%d:\n    mov %s, 1\n.L%d:\n",
                    ax, bx, jcc, lt, ax, ax, le, lt, ax, le);
        }
    }
}

static void gen_stmt(Stmt *s, FILE *out) {
    if (!s) return;
    const char *ax = reg_ax(), *bx = reg_bx(), *bp = reg_bp();
    switch (s->kind) {
        case STMT_BLOCK:
            for (Stmt *c = s->body; c; c = c->next) gen_stmt(c, out);
            break;
        case STMT_VAR:
            if (s->expr) {
                gen_expr(s->expr, out);
                int off = find_var(s->name, s->line);
                fprintf(out, "    mov [%s%d], %s\n", bp, off, ax);
            }
            break;
        case STMT_RETURN:
            if (s->expr) gen_expr(s->expr, out);
            else fprintf(out, "    xor %s, %s\n", ax, ax);
            emit_epilogue(out);
            break;
        case STMT_EXPR:
            gen_expr(s->expr, out);
            break;
        case STMT_ASM:
            fprintf(out, "    %s\n", s->text);
            break;
        case STMT_IF: {
            int lelse = label_id++, lend = label_id++;
            gen_expr(s->expr, out);
            fprintf(out, "    xor %s, %s\n    cmp %s, %s\n    je .L%d\n", bx, bx, ax, bx, lelse);
            gen_stmt(s->then_branch, out);
            fprintf(out, "    jmp .L%d\n.L%d:\n", lend, lelse);
            if (s->else_branch) gen_stmt(s->else_branch, out);
            fprintf(out, ".L%d:\n", lend);
            break;
        }
        case STMT_BREAK:
            if (loop_sp <= 0) die(s->line, "break outside loop or switch");
            fprintf(out, "    jmp .L%d\n", loop_end[loop_sp - 1]);
            break;
        case STMT_CONTINUE:
            if (loop_sp <= 0) die(s->line, "continue outside loop");
            fprintf(out, "    jmp .L%d\n", loop_top[loop_sp - 1]);
            break;
        case STMT_WHILE: {
            int ltop = label_id++, lend = label_id++;
            if (loop_sp >= 16) die(s->line, "loops nested too deep");
            loop_top[loop_sp] = ltop; loop_end[loop_sp] = lend; loop_sp++;
            fprintf(out, ".L%d:\n", ltop);
            gen_expr(s->expr, out);
            fprintf(out, "    xor %s, %s\n    cmp %s, %s\n    je .L%d\n", bx, bx, ax, bx, lend);
            gen_stmt(s->then_branch, out);
            fprintf(out, "    jmp .L%d\n.L%d:\n", ltop, lend);
            loop_sp--;
            break;
        }
        case STMT_DOWHILE: {
            int lbody = label_id++, lcond = label_id++, lend = label_id++;
            if (loop_sp >= 16) die(s->line, "loops nested too deep");
            loop_top[loop_sp] = lcond; loop_end[loop_sp] = lend; loop_sp++;
            fprintf(out, ".L%d:\n", lbody);
            gen_stmt(s->then_branch, out);
            fprintf(out, ".L%d:\n", lcond);
            gen_expr(s->expr, out);
            fprintf(out, "    xor %s, %s\n    cmp %s, %s\n    jne .L%d\n.L%d:\n", bx, bx, ax, bx, lbody, lend);
            loop_sp--;
            break;
        }
        case STMT_SWITCH: {
            int lend = label_id++;
            int default_lbl = -1;
            int case_lbls[MAX_CASES];
            int ncases = 0;
            gen_expr(s->expr, out);
            fprintf(out, "    mov %s, %s\n", bx, ax);
            if (s->body) {
                for (Stmt *c = s->body->body; c; c = c->next) {
                    if (c->kind == STMT_CASE && ncases < MAX_CASES) {
                        int cl = label_id++;
                        case_lbls[ncases++] = cl;
                        fprintf(out, "    cmp %s, %ld\n    je .L%d\n", bx, c->case_val, cl);
                    } else if (c->kind == STMT_DEFAULT) {
                        default_lbl = label_id++;
                    }
                }
            }
            fprintf(out, "    jmp .L%d\n", default_lbl >= 0 ? default_lbl : lend);
            if (loop_sp >= 16) die(s->line, "switch/loop nested too deep");
            loop_top[loop_sp] = (loop_sp > 0) ? loop_top[loop_sp - 1] : lend;
            loop_end[loop_sp] = lend;
            loop_sp++;
            int ci = 0;
            if (s->body) {
                for (Stmt *c = s->body->body; c; c = c->next) {
                    if (c->kind == STMT_CASE && ci < ncases) {
                        fprintf(out, ".L%d:\n", case_lbls[ci++]);
                    } else if (c->kind == STMT_DEFAULT && default_lbl >= 0) {
                        fprintf(out, ".L%d:\n", default_lbl);
                    } else {
                        gen_stmt(c, out);
                    }
                }
            }
            fprintf(out, ".L%d:\n", lend);
            loop_sp--;
            break;
        }
        case STMT_CASE:
        case STMT_DEFAULT:
            break;
    }
}

void codegen_program(Func *funcs, FILE *out, int bits, int is_shared) {
    cg_bits = bits;
    label_id = 0; str_count = 0; loop_sp = 0;
    const char *bp = reg_bp(), *sp = reg_sp(), *bx = reg_bx();
    int slot = slot_size();
    int has_main = 0, has_start = 0;
    for (Func *f = funcs; f; f = f->next) {
        if (strcmp(f->name, "main") == 0) has_main = 1;
        if (strcmp(f->name, "_start") == 0) has_start = 1;
    }
    fprintf(out, "; Generated by pcc (ProOS GNU-Compatible C Compiler 0.7.0)\nbits %d\n", bits);
    if (cg_compile_only)              fprintf(out, "; relocatable object module (-c)\n\n");
    else if (!is_shared && has_main)  fprintf(out, "    call main\n    hlt\n\n");
    else if (!is_shared && has_start) fprintf(out, "; entry point: _start\n\n");
    else if (is_shared)               fprintf(out, "; shared library module (no main entry)\n\n");
    else                              fprintf(out, "\n");

    for (Func *f = funcs; f; f = f->next) {
        var_count = 0; local_bytes = 0;
        for (int i = 0; i < f->param_count; i++) add_var(f->params[i], (slot * 2) + i * slot);
        collect_locals(f->body);
        if (cg_bits == 64 && (local_bytes % 16) != 0) local_bytes += 16 - (local_bytes % 16);
        fprintf(out, "%s:\n    push %s\n    mov %s, %s\n", f->name, bp, bp, sp);
        if (local_bytes > 0) fprintf(out, "    mov %s, %d\n    sub %s, %s\n", bx, local_bytes, sp, bx);
        gen_stmt(f->body, out);
        if (!ends_with_return(f->body)) emit_epilogue(out);
        fprintf(out, "\n");
    }
    for (int i = 0; i < str_count; i++) fprintf(out, ".S%d:\n    db \"%s\", 0\n", i, str_pool[i]);
}

static void gen_non_x86_stub(Func *funcs, FILE *out, const char *mode) {
    fprintf(out, "; Generated by pcc 0.7.0 for mode=%s\n", mode);
    if (strcmp(mode, "arm32") == 0) {
        fprintf(out, ".syntax unified\n.arm\n.text\n\n");
        for (Func *f = funcs; f; f = f->next)
            fprintf(out, ".global %s\n%s:\n    push {fp, lr}\n    add fp, sp, #4\n    mov r0, #0\n    sub sp, fp, #4\n    pop {fp, pc}\n\n", f->name, f->name);
    } else if (strcmp(mode, "arm64") == 0) {
        fprintf(out, ".text\n\n");
        for (Func *f = funcs; f; f = f->next)
            fprintf(out, ".global %s\n%s:\n    stp x29, x30, [sp, #-16]!\n    mov x29, sp\n    mov w0, #0\n    ldp x29, x30, [sp], #16\n    ret\n\n", f->name, f->name);
    } else {
        fprintf(out, ".text\n\n");
        for (Func *f = funcs; f; f = f->next)
            fprintf(out, ".global %s\n%s:\n    addi sp, sp, -16\n    li a0, 0\n    addi sp, sp, 16\n    ret\n\n", f->name, f->name);
    }
}

void codegen_program_mode(Func *funcs, FILE *out, const char *mode, int is_shared) {
    if (strcmp(mode, "i8086") == 0) codegen_program(funcs, out, 16, is_shared);
    else if (strcmp(mode, "i386") == 0 || strcmp(mode, "i686") == 0) { fprintf(out, "; arch-mode: %s\n", mode); codegen_program(funcs, out, 32, is_shared); }
    else if (strcmp(mode, "amd64") == 0 || strcmp(mode, "x86_64") == 0) { fprintf(out, "; arch-mode: %s\n", mode); codegen_program(funcs, out, 64, is_shared); }
    else gen_non_x86_stub(funcs, out, mode);
}
