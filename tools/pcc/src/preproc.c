#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pcc.h"
#include "preproc.h"

#define MAX_MACROS 128
#define MAX_PP_OUT (256 * 1024)

typedef struct {
    char name[64];
    char value[128];
} Macro;

static Macro macros[MAX_MACROS];
static int macro_count = 0;

static void add_macro(const char *name, const char *val) {
    for (int i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, name) == 0) {
            snprintf(macros[i].value, sizeof(macros[i].value), "%.127s", val);
            return;
        }
    }
    if (macro_count >= MAX_MACROS) die(0, "too many #define macros");
    snprintf(macros[macro_count].name, sizeof(macros[macro_count].name), "%.63s", name);
    snprintf(macros[macro_count].value, sizeof(macros[macro_count].value), "%.127s", val);
    macro_count++;
}

static const char *find_macro(const char *name) {
    for (int i = 0; i < macro_count; i++) {
        if (strcmp(macros[i].name, name) == 0) return macros[i].value;
    }
    return NULL;
}

static void append_str(char *out, size_t *len, const char *s) {
    size_t sl = strlen(s);
    if (*len + sl + 1 >= MAX_PP_OUT) die(0, "preprocessor output overflow");
    memcpy(out + *len, s, sl);
    *len += sl;
    out[*len] = '\0';
}

static void append_char(char *out, size_t *len, char c) {
    if (*len + 2 >= MAX_PP_OUT) die(0, "preprocessor output overflow");
    out[(*len)++] = c;
    out[*len] = '\0';
}

static void get_dir(const char *path, char *dir, size_t max) {
    const char *slash = strrchr(path, '/');
    if (!slash) { snprintf(dir, max, "."); return; }
    size_t n = (size_t)(slash - path);
    if (n >= max) n = max - 1;
    memcpy(dir, path, n);
    dir[n] = '\0';
}

static void pp_run(const char *path, char *out, size_t *len, int depth) {
    if (depth > 8) die(0, "#include nesting too deep");
    char *src = read_entire_file(path);
    char base_dir[256];
    get_dir(path, base_dir, sizeof(base_dir));

    const char *p = src;
    while (*p) {
        if (*p == '#') {
            p++;
            while (*p == ' ' || *p == '\t') p++;
            if (strncmp(p, "define", 6) == 0 && isspace((unsigned char)p[6])) {
                p += 6;
                while (*p == ' ' || *p == '\t') p++;
                char name[64]; int ni = 0;
                while ((isalnum((unsigned char)*p) || *p == '_') && ni < 63) name[ni++] = *p++;
                name[ni] = '\0';
                while (*p == ' ' || *p == '\t') p++;
                char val[128]; int vi = 0;
                while (*p && *p != '\n' && *p != '\r' && vi < 127) val[vi++] = *p++;
                while (vi > 0 && (val[vi - 1] == ' ' || val[vi - 1] == '\t')) vi--;
                val[vi] = '\0';
                add_macro(name, val);
                if (*p == '\n') { append_char(out, len, '\n'); p++; }
                continue;
            }
            if (strncmp(p, "include", 7) == 0 && isspace((unsigned char)p[7])) {
                p += 7;
                while (*p == ' ' || *p == '\t') p++;
                if (*p == '"') {
                    p++;
                    char inc[128]; int ii = 0;
                    while (*p && *p != '"' && ii < 127) inc[ii++] = *p++;
                    inc[ii] = '\0';
                    while (*p && *p != '\n') p++;
                    if (*p == '\n') p++;
                    char full[512];
                    snprintf(full, sizeof(full), "%s/%s", base_dir, inc);
                    pp_run(full, out, len, depth + 1);
                    append_char(out, len, '\n');
                    continue;
                }
            }
            /* Skip unknown directive lines cleanly */
            while (*p && *p != '\n') p++;
            if (*p == '\n') { append_char(out, len, '\n'); p++; }
            continue;
        }

        if (isalpha((unsigned char)*p) || *p == '_') {
            char ident[128]; int n = 0;
            while ((isalnum((unsigned char)*p) || *p == '_') && n < 127) ident[n++] = *p++;
            ident[n] = '\0';
            const char *mval = find_macro(ident);
            append_str(out, len, mval ? mval : ident);
            continue;
        }
        append_char(out, len, *p++);
    }
    free(src);
}

char *preprocess_file(const char *path) {
    macro_count = 0;
    char *out = (char *)calloc(1, MAX_PP_OUT);
    if (!out) die(0, "out of memory");
    size_t len = 0;
    pp_run(path, out, &len, 0);
    return out;
}
