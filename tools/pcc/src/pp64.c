#include "pp64.h"
#include <string.h>
#include <stdio.h>
#include <ctype.h>

void pp64_init(pp64_ctx_t *ctx) {
    memset(ctx, 0, sizeof(*ctx));
}

int pp64_define(pp64_ctx_t *ctx, const char *name, const char *value) {
    if (!ctx || !name) return -1;
    for (int i = 0; i < ctx->count; i++) {
        if (ctx->macros[i].active && strcmp(ctx->macros[i].name, name) == 0) {
            strncpy(ctx->macros[i].value, value ? value : "", sizeof(ctx->macros[i].value) - 1);
            return 0;
        }
    }
    if (ctx->count >= PP64_MAX_MACROS) return -2;
    pp64_macro_t *m = &ctx->macros[ctx->count++];
    strncpy(m->name, name, sizeof(m->name) - 1);
    strncpy(m->value, value ? value : "", sizeof(m->value) - 1);
    m->active = 1;
    return 0;
}

int pp64_undef(pp64_ctx_t *ctx, const char *name) {
    if (!ctx || !name) return -1;
    for (int i = 0; i < ctx->count; i++) {
        if (ctx->macros[i].active && strcmp(ctx->macros[i].name, name) == 0) {
            ctx->macros[i].active = 0;
            return 0;
        }
    }
    return -1;
}

const char *pp64_lookup(const pp64_ctx_t *ctx, const char *name) {
    if (!ctx || !name) return 0;
    for (int i = 0; i < ctx->count; i++) {
        if (ctx->macros[i].active && strcmp(ctx->macros[i].name, name) == 0) {
            return ctx->macros[i].value;
        }
    }
    return 0;
}

int pp64_is_emitting(const pp64_ctx_t *ctx) {
    for (int i = 0; i < ctx->if_depth; i++) {
        if (!ctx->if_stack[i]) return 0;
    }
    return 1;
}

int pp64_process_line(pp64_ctx_t *ctx, const char *line, char *out, int out_sz) {
    if (!ctx || !line || !out || out_sz <= 0) return -1;
    out[0] = '\0';
    const char *p = line;
    while (*p == ' ' || *p == '\t') p++;

    if (*p == '#') {
        p++;
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, "ifdef", 5) == 0 && isspace((unsigned char)p[5])) {
            char name[64];
            sscanf(p + 5, "%63s", name);
            if (ctx->if_depth < PP64_MAX_DEPTH) {
                ctx->if_stack[ctx->if_depth++] = (pp64_lookup(ctx, name) != 0);
            }
            return 0;
        }
        if (strncmp(p, "ifndef", 6) == 0 && isspace((unsigned char)p[6])) {
            char name[64];
            sscanf(p + 6, "%63s", name);
            if (ctx->if_depth < PP64_MAX_DEPTH) {
                ctx->if_stack[ctx->if_depth++] = (pp64_lookup(ctx, name) == 0);
            }
            return 0;
        }
        if (strncmp(p, "else", 4) == 0) {
            if (ctx->if_depth > 0) ctx->if_stack[ctx->if_depth - 1] = !ctx->if_stack[ctx->if_depth - 1];
            return 0;
        }
        if (strncmp(p, "endif", 5) == 0) {
            if (ctx->if_depth > 0) ctx->if_depth--;
            return 0;
        }
        if (!pp64_is_emitting(ctx)) return 0;
        if (strncmp(p, "define", 6) == 0 && isspace((unsigned char)p[6])) {
            p += 6;
            while (*p == ' ' || *p == '\t') p++;
            char name[64];
            int k = 0;
            while ((isalnum((unsigned char)*p) || *p == '_') && k < 63) name[k++] = *p++;
            name[k] = '\0';
            while (*p == ' ' || *p == '\t') p++;
            pp64_define(ctx, name, p);
            return 0;
        }
        if (strncmp(p, "undef", 5) == 0 && isspace((unsigned char)p[5])) {
            char name[64];
            sscanf(p + 5, "%63s", name);
            pp64_undef(ctx, name);
            return 0;
        }
        return 0;
    }

    if (!pp64_is_emitting(ctx)) return 0;

    int o = 0;
    const char *s = line;
    while (*s && o + 1 < out_sz) {
        if (isalpha((unsigned char)*s) || *s == '_') {
            char id[64];
            int k = 0;
            while ((isalnum((unsigned char)*s) || *s == '_') && k < 63) id[k++] = *s++;
            id[k] = '\0';
            const char *rep = pp64_lookup(ctx, id);
            const char *src = rep ? rep : id;
            while (*src && o + 1 < out_sz) out[o++] = *src++;
        } else {
            out[o++] = *s++;
        }
    }
    out[o] = '\0';
    return o;
}
