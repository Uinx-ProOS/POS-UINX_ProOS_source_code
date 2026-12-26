#include "ir64.h"
#include <string.h>

static const char *SYSV_ARGS[6] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};

void ir64_init(ir_module_t *m) {
    memset(m, 0, sizeof(*m));
    m->next_vreg = 1;
}

int ir64_new_vreg(ir_module_t *m) {
    return m->next_vreg++;
}

int ir64_begin_func(ir_module_t *m, const char *name, int param_count, int is_global) {
    if (!m || m->nfuncs >= IR_MAX_FUNCS) return -1;
    int idx = m->nfuncs++;
    ir_func_t *f = &m->funcs[idx];
    strncpy(f->name, name ? name : "fn", sizeof(f->name) - 1);
    f->name[sizeof(f->name) - 1] = '\0';
    f->param_count = param_count;
    f->start_idx = m->ninstr;
    f->end_idx = m->ninstr;
    f->is_global = is_global;
    return idx;
}

void ir64_end_func(ir_module_t *m, int func_idx) {
    if (!m || func_idx < 0 || func_idx >= m->nfuncs) return;
    m->funcs[func_idx].end_idx = m->ninstr;
}

int ir64_emit(ir_module_t *m, ir_op_t op, int dst, int a, int b, int64_t imm, const char *sym) {
    if (!m || m->ninstr >= IR_MAX_INSTRS) return -1;
    int idx = m->ninstr++;
    ir_instr_t *ins = &m->instrs[idx];
    ins->op = op;
    ins->dst = dst;
    ins->a = a;
    ins->b = b;
    ins->imm = imm;
    if (sym) {
        strncpy(ins->sym, sym, sizeof(ins->sym) - 1);
        ins->sym[sizeof(ins->sym) - 1] = '\0';
    } else {
        ins->sym[0] = '\0';
    }
    return idx;
}

int ir64_fold_constants(ir_module_t *m) {
    int folded = 0;
    for (int i = 0; i < m->ninstr; i++) {
        ir_instr_t *ins = &m->instrs[i];
        if (ins->op != IR_ADD && ins->op != IR_SUB && ins->op != IR_MUL) continue;
        int ca = -1, cb = -1;
        for (int j = i - 1; j >= 0; j--) {
            if (ca < 0 && m->instrs[j].op == IR_CONST && m->instrs[j].dst == ins->a) ca = j;
            if (cb < 0 && m->instrs[j].op == IR_CONST && m->instrs[j].dst == ins->b) cb = j;
            if (ca >= 0 && cb >= 0) break;
        }
        if (ca >= 0 && cb >= 0) {
            int64_t va = m->instrs[ca].imm;
            int64_t vb = m->instrs[cb].imm;
            int64_t res = 0;
            if (ins->op == IR_ADD) res = va + vb;
            else if (ins->op == IR_SUB) res = va - vb;
            else if (ins->op == IR_MUL) res = va * vb;
            ins->op = IR_CONST;
            ins->a = 0;
            ins->b = 0;
            ins->imm = res;
            folded++;
        }
    }
    return folded;
}

static int slot_off(int vreg) {
    return vreg * 8;
}

void ir64_emit_asm(const ir_module_t *m, FILE *out) {
    if (!m || !out) return;
    fprintf(out, "bits 64\nsection .text\n\n");

    for (int fi = 0; fi < m->nfuncs; fi++) {
        const ir_func_t *f = &m->funcs[fi];
        if (f->is_global) fprintf(out, "global %s\n", f->name);
        fprintf(out, "%s:\n", f->name);
        fprintf(out, "    push rbp\n");
        fprintf(out, "    mov rbp, rsp\n");
        fprintf(out, "    sub rsp, %d\n", (m->next_vreg + 4) * 8);

        for (int p = 0; p < f->param_count && p < 6; p++) {
            fprintf(out, "    mov [rbp-%d], %s\n", slot_off(p + 1), SYSV_ARGS[p]);
        }

        for (int i = f->start_idx; i < f->end_idx; i++) {
            const ir_instr_t *ins = &m->instrs[i];
            switch (ins->op) {
                case IR_CONST:
                    fprintf(out, "    mov rax, %lld\n", (long long)ins->imm);
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_MOV:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_ADD:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    add rax, [rbp-%d]\n", slot_off(ins->b));
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_SUB:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    sub rax, [rbp-%d]\n", slot_off(ins->b));
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_MUL:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    imul rax, [rbp-%d]\n", slot_off(ins->b));
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_LOAD_GLOBAL:
                    fprintf(out, "    mov rax, [rel %s]\n", ins->sym);
                    fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    break;
                case IR_STORE_GLOBAL:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    mov [rel %s], rax\n", ins->sym);
                    break;
                case IR_LABEL:
                    fprintf(out, ".L%lld:\n", (long long)ins->imm);
                    break;
                case IR_JMP:
                    fprintf(out, "    jmp .L%lld\n", (long long)ins->imm);
                    break;
                case IR_BZ:
                    fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    fprintf(out, "    test rax, rax\n");
                    fprintf(out, "    jz .L%lld\n", (long long)ins->imm);
                    break;
                case IR_CALL:
                    fprintf(out, "    call %s\n", ins->sym);
                    if (ins->dst > 0) {
                        fprintf(out, "    mov [rbp-%d], rax\n", slot_off(ins->dst));
                    }
                    break;
                case IR_RET:
                    if (ins->a > 0) {
                        fprintf(out, "    mov rax, [rbp-%d]\n", slot_off(ins->a));
                    }
                    fprintf(out, "    mov rsp, rbp\n");
                    fprintf(out, "    pop rbp\n");
                    fprintf(out, "    ret\n");
                    break;
                default:
                    break;
            }
        }
        fprintf(out, "\n");
    }
}
