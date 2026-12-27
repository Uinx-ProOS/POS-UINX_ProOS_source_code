#include "pelf_reloc_emit.h"
#include <ctype.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "pas.h"
#include "symtab.h"
#include "expr.h"
#include "encoder.h"

static void split_operands(char *args, char **op1, char **op2) {
    *op1 = trim(args);
    *op2 = NULL;
    char *comma = strchr(*op1, ',');
    if (comma) {
        *comma = '\0';
        *op1 = trim(*op1);
        *op2 = trim(comma + 1);
    }
}

static int parse_mem_operand(const char *s, Operand *out) {
    out->is_mem = 0;
    out->base = NULL;
    out->disp = 0;
    size_t len = strlen(s);
    if (len < 3 || s[0] != '[' || s[len - 1] != ']') return 0;

    char inner[128];
    if (len - 2 >= sizeof(inner)) die("memory operand too long");
    memcpy(inner, s + 1, len - 2);
    inner[len - 2] = '\0';
    char *p = trim(inner);

    /* Read base register name */
    char rname[16];
    int n = 0;
    while (*p && isalnum((unsigned char)*p) && n < 15) rname[n++] = *p++;
    rname[n] = '\0';
    const RegDef *base = find_reg(rname);
    if (!base) die("invalid base register in memory operand");

    p = trim(p);
    int32_t disp = 0;
    if (*p != '\0') {
        if (*p == '+') disp = (int32_t)eval_expr(trim(p + 1));
        else if (*p == '-') disp = -(int32_t)eval_expr(trim(p + 1));
        else die("expected + or - in memory operand");
    }

    out->is_mem = 1;
    out->base = base;
    out->disp = disp;
    return 1;
}

void parse_line(char *raw) {
    char *semi = strchr(raw, ';');
    if (semi) *semi = '\0';
    char *line = trim(raw);
    if (*line == '\0') return;

    char *colon = strchr(line, ':');
    if (colon) {
        char *p = line;
        int valid = 1;
        while (p < colon) {
            if (!(isalnum((unsigned char)*p) || *p == '_' || *p == '.')) { valid = 0; break; }
            p++;
        }
        if (valid && colon > line) {
            *colon = '\0';
            if (g_asm.pass == 1) sym_add(trim(line), g_asm.pc);
            line = trim(colon + 1);
            if (*line == '\0') return;
        }
    }

    char mnem[32];
    int n = 0;
    while (*line && !isspace((unsigned char)*line) && n < 31) mnem[n++] = *line++;
    mnem[n] = '\0';
    char *args = trim(line);

    if (str_eq_ci(mnem, "bits")) {
        int b = (int)eval_expr(args);
        if (b != 16 && b != 32 && b != 64) die("bits must be 16, 32, or 64");
        g_asm.bits = b;
        return;
    }
    if (str_eq_ci(mnem, "org")) {
        g_asm.org_addr = (uint32_t)eval_expr(args);
        g_asm.pc = g_asm.org_addr;
        return;
    }
    if (str_eq_ci(mnem, "db") || str_eq_ci(mnem, "dw") || str_eq_ci(mnem, "dd")) {
        int sz = str_eq_ci(mnem, "db") ? 1 : (str_eq_ci(mnem, "dw") ? 2 : 4);
        char *p = args;
        while (*p) {
            while (*p && isspace((unsigned char)*p)) p++;
            if (*p == '"' || *p == '\'') {
                char q = *p++;
                while (*p && *p != q) emit8((uint8_t)*p++);
                if (*p == q) p++;
            } else {
                char *comma = strchr(p, ',');
                if (comma) *comma = '\0';
                long v = eval_expr(trim(p));
                if (sz == 1) emit8((uint8_t)v);
                else if (sz == 2) emit16((uint16_t)v);
                else emit32((uint32_t)v);
                if (!comma) break;
                p = comma + 1;
                continue;
            }
            while (*p && isspace((unsigned char)*p)) p++;
            if (*p == ',') p++;
        }
        return;
    }
    if (str_eq_ci(mnem, "times")) {
        char *p = args, *dbp = NULL;
        for (char *s = p; *s; s++) {
            if (isspace((unsigned char)s[0]) && tolower((unsigned char)s[1]) == 'd' &&
                tolower((unsigned char)s[2]) == 'b' && isspace((unsigned char)s[3])) {
                dbp = s;
                break;
            }
        }
        if (!dbp) die("times currently supports: times <expr> db <byte>");
        *dbp = '\0';
        long count = eval_expr(trim(p));
        if (count < 0) die("negative times count");
        uint8_t val = (uint8_t)eval_expr(trim(dbp + 3));
        for (long i = 0; i < count; i++) emit8(val);
        return;
    }

    if (str_eq_ci(mnem, "nop"))   { emit8(0x90); return; }
    if (str_eq_ci(mnem, "cli"))   { emit8(0xFA); return; }
    if (str_eq_ci(mnem, "sti"))   { emit8(0xFB); return; }
    if (str_eq_ci(mnem, "hlt"))   { emit8(0xF4); return; }
    if (str_eq_ci(mnem, "ret"))   { emit8(0xC3); return; }
    if (str_eq_ci(mnem, "cld"))   { emit8(0xFC); return; }
    if (str_eq_ci(mnem, "std"))   { emit8(0xFD); return; }
    if (str_eq_ci(mnem, "iret"))  { emit8(0xCF); return; }
    if (str_eq_ci(mnem, "pusha")) { emit8(0x60); return; }
    if (str_eq_ci(mnem, "popa"))  { emit8(0x61); return; }

    if (str_eq_ci(mnem, "int")) {
        emit8(0xCD);
        emit8((uint8_t)eval_expr(args));
        return;
    }
    if (str_eq_ci(mnem, "push")) {
        const RegDef *r = find_reg(args);
        if (!r || r->size == 1) die("push requires 16/32/64-bit register");
        emit_size_prefix(r->size);
        if (g_asm.bits == 64 && r->id >= 8) emit8(0x41);
        emit8((uint8_t)(0x50 + (r->id & 7)));
        return;
    }
    if (str_eq_ci(mnem, "pop")) {
        const RegDef *r = find_reg(args);
        if (!r || r->size == 1) die("pop requires 16/32/64-bit register");
        emit_size_prefix(r->size);
        if (g_asm.bits == 64 && r->id >= 8) emit8(0x41);
        emit8((uint8_t)(0x58 + (r->id & 7)));
        return;
    }
    if (str_eq_ci(mnem, "jmp") || str_eq_ci(mnem, "call")) {
        emit8(str_eq_ci(mnem, "jmp") ? 0xE9 : 0xE8);
        uint32_t target = 0;
        int is_ident = (args[0] == '_' || isalpha((unsigned char)args[0]));
        for (const char *q = args; is_ident && *q; q++) {
            if (!(*q == '_' || isalnum((unsigned char)*q))) is_ident = 0;
        }
        if (g_asm.bits != 16 && is_ident && !sym_find(args, &target)) {
            if (g_asm.pass == 2) {
                pelf_reloc_add(g_asm.out_len, PELF_RELOC_REL32, -4, args);
            }
            emit32(0);
            return;
        }
        target = (uint32_t)eval_expr(args);
        if (g_asm.bits == 16) emit16((uint16_t)((int32_t)target - (int32_t)(g_asm.pc + 2)));
        else emit32((uint32_t)((int32_t)target - (int32_t)(g_asm.pc + 4)));
        return;
    }
    if (str_eq_ci(mnem, "je") || str_eq_ci(mnem, "jz") ||
        str_eq_ci(mnem, "jne") || str_eq_ci(mnem, "jnz")) {
        uint8_t jcc = (str_eq_ci(mnem, "je") || str_eq_ci(mnem, "jz")) ? 0x84 : 0x85;
        emit8(0x0F);
        emit8(jcc);
        uint32_t target = (uint32_t)eval_expr(args);
        if (g_asm.bits == 16) emit16((uint16_t)((int32_t)target - (int32_t)(g_asm.pc + 2)));
        else emit32((uint32_t)((int32_t)target - (int32_t)(g_asm.pc + 4)));
        return;
    }

    char *op1 = NULL, *op2 = NULL;
    split_operands(args, &op1, &op2);
    if (!op1 || !op2) {
        char buf[64];
        snprintf(buf, sizeof(buf), "unknown instruction: %s", mnem);
        die(buf);
    }

    const RegDef *dst = find_reg(op1);
    const RegDef *src = find_reg(op2);
    Operand mdst, msrc;
    int is_mdst = parse_mem_operand(op1, &mdst);
    int is_msrc = parse_mem_operand(op2, &msrc);

    if (str_eq_ci(mnem, "mov")) {
        if (is_mdst && src) {
            emit_rm_r(src->size == 1 ? 0x88 : 0x89, src, &mdst);
            return;
        }
        if (dst && is_msrc) {
            emit_rm_r(dst->size == 1 ? 0x8A : 0x8B, dst, &msrc);
            return;
        }
        if (!dst) die("mov destination must be a register or [mem]");
        if (src) {
            emit_alu_rr(0x88, dst, src);
        } else {
            long imm = eval_expr(op2);
            if (dst->size == 1) {
                emit8((uint8_t)(0xB0 + dst->id));
                emit8((uint8_t)imm);
            } else {
                emit_size_prefix(dst->size);
                emit8((uint8_t)(0xB8 + dst->id));
                if (dst->size == 2) emit16((uint16_t)imm);
                else emit32((uint32_t)imm);
            }
        }
        return;
    }
    if (str_eq_ci(mnem, "xor") && dst && src) { emit_alu_rr(0x30, dst, src); return; }
    if (str_eq_ci(mnem, "add") && dst && src) { emit_alu_rr(0x00, dst, src); return; }
    if (str_eq_ci(mnem, "sub") && dst && src) { emit_alu_rr(0x28, dst, src); return; }
    if (str_eq_ci(mnem, "cmp") && dst && src) { emit_alu_rr(0x38, dst, src); return; }

    die("unsupported instruction or operands");
}
