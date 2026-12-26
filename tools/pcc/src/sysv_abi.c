/*
 * sysv_abi.c - System V AMD64 ABI register helpers + global variable table
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include <string.h>
#include "sysv_abi.h"

static const char *const g_arg_regs[6] = {
    "rdi", "rsi", "rdx", "rcx", "r8", "r9"
};

static GlobalVar g_globals[PCC_MAX_GLOBALS];
static int g_global_count = 0;

const char *sysv_arg_reg(int index) {
    if (index < 0 || index >= 6) return NULL;
    return g_arg_regs[index];
}

int sysv_max_reg_args(void) { return 6; }

void global_registry_reset(void) { g_global_count = 0; }

int global_add(const char *name, long init_val, int size, int is_static, int has_init) {
    if (!name || g_global_count >= PCC_MAX_GLOBALS) return -1;
    GlobalVar *g = &g_globals[g_global_count++];
    snprintf(g->name, sizeof(g->name), "%.63s", name);
    g->init_val = init_val;
    g->size = (size > 0) ? size : 8;
    g->is_static = is_static;
    g->has_init = has_init;
    return g_global_count - 1;
}

int global_exists(const char *name) {
    for (int i = 0; i < g_global_count; i++) {
        if (strcmp(g_globals[i].name, name) == 0) return 1;
    }
    return 0;
}

void global_emit_data_section(FILE *out, int bits) {
    if (g_global_count == 0) return;
    fprintf(out, "\n; --- global variables ---\n");
    for (int i = 0; i < g_global_count; i++) {
        GlobalVar *g = &g_globals[i];
        fprintf(out, "%s:\n", g->name);
        if (bits == 64)      fprintf(out, "    dq %ld\n", g->has_init ? g->init_val : 0L);
        else if (bits == 32) fprintf(out, "    dd %ld\n", g->has_init ? g->init_val : 0L);
        else                 fprintf(out, "    dw %ld\n", g->has_init ? g->init_val : 0L);
    }
}

void sysv_emit_prologue_saves(FILE *out, int param_count) {
    int n = (param_count > 6) ? 6 : param_count;
    for (int i = 0; i < n; i++) {
        fprintf(out, "    mov [rbp-%d], %s\n", (i + 1) * 8, g_arg_regs[i]);
    }
}

void sysv_emit_call(FILE *out, const char *fn_name, int arg_count) {
    int n = (arg_count > 6) ? 6 : arg_count;
    for (int i = n - 1; i >= 0; i--) {
        fprintf(out, "    pop %s\n", g_arg_regs[i]);
    }
    fprintf(out, "    call %s\n", fn_name);
}
