#include "selfhost_globals.h"
#include <string.h>

void sh_globals_init(sh_globals_table_t *t) {
    memset(t, 0, sizeof(*t));
}

int sh_globals_find(const sh_globals_table_t *t, const char *name) {
    if (!t || !name) return -1;
    for (int i = 0; i < t->count; i++) {
        if (strcmp(t->items[i].name, name) == 0) return i;
    }
    return -1;
}

int sh_globals_add_int(sh_globals_table_t *t, const char *name, uint32_t size,
                       int64_t init_val, int is_export) {
    if (!t || !name || t->count >= SH_MAX_GLOBALS) return -1;
    int existing = sh_globals_find(t, name);
    if (existing >= 0) return existing;
    int idx = t->count++;
    sh_global_t *g = &t->items[idx];
    strncpy(g->name, name, sizeof(g->name) - 1);
    g->sec = (init_val == 0) ? SH_SEC_BSS : SH_SEC_DATA;
    g->size = size ? size : 8;
    g->init_val = init_val;
    g->is_export = is_export;
    return idx;
}

int sh_globals_add_bss(sh_globals_table_t *t, const char *name, uint32_t size, int is_export) {
    return sh_globals_add_int(t, name, size, 0, is_export);
}

int sh_globals_add_str(sh_globals_table_t *t, const char *name, const char *str) {
    if (!t || !name || !str || t->count >= SH_MAX_GLOBALS) return -1;
    int idx = t->count++;
    sh_global_t *g = &t->items[idx];
    strncpy(g->name, name, sizeof(g->name) - 1);
    strncpy(g->str_val, str, sizeof(g->str_val) - 1);
    g->sec = SH_SEC_RODATA;
    g->size = (uint32_t)strlen(str) + 1u;
    g->has_str = 1;
    return idx;
}

void sh_globals_emit_asm(const sh_globals_table_t *t, FILE *out) {
    if (!t || !out) return;

    fprintf(out, "section .rodata\n");
    for (int i = 0; i < t->count; i++) {
        const sh_global_t *g = &t->items[i];
        if (g->sec == SH_SEC_RODATA && g->has_str) {
            fprintf(out, "%s: db \"%s\", 0\n", g->name, g->str_val);
        }
    }

    fprintf(out, "\nsection .data\n");
    for (int i = 0; i < t->count; i++) {
        const sh_global_t *g = &t->items[i];
        if (g->sec == SH_SEC_DATA) {
            if (g->is_export) fprintf(out, "global %s\n", g->name);
            const char *dir = (g->size == 1) ? "db" : (g->size == 2) ? "dw" : (g->size == 4) ? "dd" : "dq";
            fprintf(out, "%s: %s %lld\n", g->name, dir, (long long)g->init_val);
        }
    }

    fprintf(out, "\nsection .bss\n");
    for (int i = 0; i < t->count; i++) {
        const sh_global_t *g = &t->items[i];
        if (g->sec == SH_SEC_BSS) {
            if (g->is_export) fprintf(out, "global %s\n", g->name);
            fprintf(out, "%s: resb %u\n", g->name, g->size);
        }
    }
}
