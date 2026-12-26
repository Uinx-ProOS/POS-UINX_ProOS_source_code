#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "pas.h"
#include "symtab.h"
#include "expr.h"

static const char *expr_p;
static long parse_expr(void);

static long parse_atom(void) {
    while (*expr_p && isspace((unsigned char)*expr_p)) expr_p++;
    if (*expr_p == '(') {
        expr_p++;
        long v = parse_expr();
        while (*expr_p && isspace((unsigned char)*expr_p)) expr_p++;
        if (*expr_p == ')') expr_p++;
        return v;
    }
    if (*expr_p == '$') {
        if (expr_p[1] == '$') { expr_p += 2; return (long)g_asm.org_addr; }
        expr_p++;
        return (long)g_asm.pc;
    }
    if (*expr_p == '\'' && expr_p[1] != '\0' && expr_p[2] == '\'') {
        long v = (unsigned char)expr_p[1];
        expr_p += 3;
        return v;
    }
    if (*expr_p == '-') {
        expr_p++;
        return -parse_atom();
    }
    if (isdigit((unsigned char)*expr_p)) {
        char *end = NULL;
        unsigned long v = strtoul(expr_p, &end, 0);
        expr_p = end;
        return (long)v;
    }
    if (isalpha((unsigned char)*expr_p) || *expr_p == '_' || *expr_p == '.') {
        char name[64];
        int n = 0;
        while ((isalnum((unsigned char)*expr_p) || *expr_p == '_' || *expr_p == '.') && n < 63)
            name[n++] = *expr_p++;
        name[n] = '\0';
        uint32_t addr = 0;
        if (sym_find(name, &addr)) return (long)addr;
        if (g_asm.pass == 2) {
            char buf[96];
            snprintf(buf, sizeof(buf), "undefined symbol: %s", name);
            die(buf);
        }
        return 0;
    }
    die("invalid expression");
    return 0;
}

static long parse_expr(void) {
    long v = parse_atom();
    for (;;) {
        while (*expr_p && isspace((unsigned char)*expr_p)) expr_p++;
        if (*expr_p == '+') { expr_p++; v += parse_atom(); }
        else if (*expr_p == '-') { expr_p++; v -= parse_atom(); }
        else break;
    }
    return v;
}

long eval_expr(const char *s) {
    expr_p = s;
    return parse_expr();
}
