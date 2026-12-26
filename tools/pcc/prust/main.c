#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

static void die(const char *msg) { fprintf(stderr, "prust: %s\n", msg); exit(1); }
static const char *find_pcc(void) { return access("./build/pcc", X_OK) == 0 ? "./build/pcc" : "pcc"; }

static char *read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) die("cannot open input file");
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) die("out of memory");
    size_t n = fread(buf, 1, (size_t)sz, f);
    buf[n] = '\0'; fclose(f); return buf;
}

static void skip_ws(const char **p) { while (**p == ' ' || **p == '\t' || **p == '\r' || **p == '\n') (*p)++; }
static void read_ident(const char **p, char *buf, size_t max) {
    size_t i = 0;
    while ((isalnum((unsigned char)**p) || **p == '_') && i + 1 < max) buf[i++] = *(*p)++;
    buf[i] = '\0';
}

static void emit_fn_header(const char **p, FILE *out) {
    char name[128], param[128], ty[64], params[512]; params[0] = '\0';
    skip_ws(p); read_ident(p, name, sizeof(name));
    skip_ws(p); if (**p != '(') die("expected '(' after fn name");
    (*p)++; int first = 1;
    for (;;) {
        skip_ws(p); if (**p == ')') { (*p)++; break; }
        read_ident(p, param, sizeof(param));
        skip_ws(p); if (**p == ':') { (*p)++; skip_ws(p); read_ident(p, ty, sizeof(ty)); }
        if (!first) strncat(params, ", ", sizeof(params) - strlen(params) - 1);
        strncat(params, "int ", sizeof(params) - strlen(params) - 1);
        strncat(params, param, sizeof(params) - strlen(params) - 1); first = 0;
        skip_ws(p); if (**p == ',') (*p)++;
    }
    skip_ws(p); int is_void = 1;
    if ((*p)[0] == '-' && (*p)[1] == '>') { *p += 2; skip_ws(p); read_ident(p, ty, sizeof(ty)); is_void = 0; }
    fprintf(out, "%s %s(%s) ", is_void ? "void" : "int", name, params);
}

int main(int argc, char **argv) {
    /* PROOS_GNU7_START */
    for (int _g = 1; _g < argc; _g++) {
        const char *_a = argv[_g];
        if (strcmp(_a, "--help") == 0 || strcmp(_a, "-h") == 0) {
            puts("Usage: prust [options] file...");
            puts("Options:");
            puts("  --help                   Display this information.");
            puts("  --version                Display compiler version information.");
            puts("  -dumpversion             Display the version of the compiler.");
            puts("  -dumpfullversion         Display the full version of the compiler.");
            puts("  -dumpmachine             Display the compiler's target processor.");
            puts("  -print-search-dirs       Display the directories in the compiler's search path.");
            puts("  --target=<triple>        Select target format/ABI.");
            puts("  -S                       Compile only; do not assemble or link.");
            puts("  -o <file>                Place the output into <file>.");
            puts("  -v                       Display the programs invoked by the compiler.");
            puts("");
            puts("For bug reporting instructions, see the ProOS repository.");
            return 0;
        }
        if (strcmp(_a, "--version") == 0 || strcmp(_a, "-V") == 0 || strcmp(_a, "-version") == 0) {
            puts("prust (ProOS Rust Toolchain) 0.6.0");
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This is free software; see the source for copying conditions.  There is NO");
            puts("warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.");
            return 0;
        }
        if (strcmp(_a, "-dumpversion") == 0 || strcmp(_a, "-dumpfullversion") == 0) { puts("0.6.0"); return 0; }
        if (strcmp(_a, "-dumpmachine") == 0) { puts("x86_64-proos-pelf"); return 0; }
        if (strcmp(_a, "-print-search-dirs") == 0) {
            puts("install: /usr/local/lib/pcc/0.6.0/");
            puts("programs: =./build/host_tool/:/usr/local/bin/");
            puts("libraries: =./plibc/:/usr/local/lib/");
            return 0;
        }
        if (strcmp(_a, "-v") == 0 && argc == 2) {
            fputs("Target: x86_64-proos-pelf\n", stderr);
            fputs("Thread model: posix\n", stderr);
            fputs("prust version 0.6.0 (ProOS Rust)\n", stderr);
            return 0;
        }
    }
    if (argc == 1) {
        fprintf(stderr, "prust: fatal error: no input files\ncompilation terminated.\n");
        return 1;
    }
    /* PROOS_GNU7_END */

    for (int _i = 1; _i < argc; _i++) {
        if (strcmp(argv[_i], "--help") == 0 || strcmp(argv[_i], "-h") == 0) {
            puts("Usage: prust [options] file.rs [output]");
            puts("GNU-compatible Rust frontend for ProOS Toolchain.");
            puts("Options:");
            puts("  --help, -h               Display this information.");
            puts("  --version, -V            Display compiler version information.");
            puts("  -dumpversion             Display the version of the compiler.");
            puts("  -dumpmachine             Display the compiler's target processor.");
            puts("  --target=<triple>        Select target format/ABI.");
            puts("  -S, --assembly           Compile only; do not assemble or link.");
            puts("  -o <file>                Place the output into <file>.");
            return 0;
        }
        if (strcmp(argv[_i], "--version") == 0 || strcmp(argv[_i], "-V") == 0) {
            puts("GNU gccrs compatible prust (ProOS Toolchain) 0.5.0-x64-gnu");
            puts("Copyright (C) 2026 ProOS Project.");
            return 0;
        }
        if (strcmp(argv[_i], "-dumpversion") == 0 || strcmp(argv[_i], "-dumpfullversion") == 0) {
            puts("0.5.0-x64-gnu");
            return 0;
        }
        if (strcmp(argv[_i], "-dumpmachine") == 0) {
            puts("x86_64-proos-pelf");
            return 0;
        }
    }
    const char *in_path = NULL, *out_path = NULL, *target = NULL;
    int asm_only = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--assembly") == 0 || strcmp(argv[i], "-S") == 0) asm_only = 1;
        else if (strncmp(argv[i], "--target=", 9) == 0) target = argv[i];
        else if (!in_path) in_path = argv[i];
        else if (!out_path) out_path = argv[i];
    }
    if (!in_path || !out_path) {
        fprintf(stderr, "prust: fatal error: no input files\ncompilation terminated.\n");
        return 1;
    }

    char *src = read_file(in_path);
    const char *tmp_c = "/tmp/prust_ir.c";
    FILE *out = fopen(tmp_c, "wb");
    if (!out) die("cannot create temp IR file");

    fprintf(out, "/* generated by prust v0.2 from %s */\n", in_path);
    const char *p = src;
    while (*p) {
        if (p[0] == '/' && p[1] == '/') { while (*p && *p != '\n') p++; continue; }
        if (strncmp(p, "fn", 2) == 0 && isspace((unsigned char)p[2])) { p += 2; emit_fn_header(&p, out); continue; }
        if (strncmp(p, "let", 3) == 0 && isspace((unsigned char)p[3])) {
            char vname[128], ty[64]; p += 3; skip_ws(&p);
            if (strncmp(p, "mut", 3) == 0 && isspace((unsigned char)p[3])) { p += 3; skip_ws(&p); }
            read_ident(&p, vname, sizeof(vname)); skip_ws(&p);
            if (*p == ':') { p++; skip_ws(&p); read_ident(&p, ty, sizeof(ty)); }
            fprintf(out, "int %s ", vname); continue;
        }
        fputc(*p++, out);
    }
    fclose(out); free(src);

    char cmd[1024];
    snprintf(cmd, sizeof(cmd), "%s %s %s %s %s",
             find_pcc(),
             target ? target : "",
             asm_only ? "--assembly" : "",
             tmp_c, out_path);
    if (system(cmd) != 0) die("pcc backend failed");
    return 0;
}
