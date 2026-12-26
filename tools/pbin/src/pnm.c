#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pbin.h"

#define PNM_VERSION "0.5.0-x64-gnu"

typedef struct {
    char name[64];
    uint32_t value;
    char type;
} NmSym;

static int g_rev = 0;

static int cmp_alpha(const void *a, const void *b) {
    int r = strcmp(((const NmSym *)a)->name, ((const NmSym *)b)->name);
    return g_rev ? -r : r;
}
static int cmp_num(const void *a, const void *b) {
    uint32_t va = ((const NmSym *)a)->value, vb = ((const NmSym *)b)->value;
    int r = (va > vb) - (va < vb);
    return g_rev ? -r : r;
}

static void pnm_help(void) {
    puts("Usage: pnm [option(s)] [file(s)]");
    puts(" List symbols in [file(s)] (PELF, .so, .pob, or binary).");
    puts("  -a, --debug-syms       Display debugger-only symbols");
    puts("  -g, --extern-only      Display only external symbols");
    puts("  -n, --numeric-sort     Sort symbols numerically by address");
    puts("  -p, --no-sort          Do not sort the symbols");
    puts("  -P, --portability      Same as --format=posix");
    puts("  -r, --reverse-sort     Reverse the sense of the sort");
    puts("  -u, --undefined-only   Display only undefined symbols");
    puts("  -h, --help             Display this information");
    puts("  -V, --version          Display this program's version number");
}

static int dump_file(const char *path, int opt_n, int opt_g, int opt_p, int opt_P, int opt_u, int multi) {
    uint32_t sz = 0;
    uint8_t *buf = pbin_read_file(path, &sz);
    if (!buf) { fprintf(stderr, "pnm: '%s': No such file\n", path); return 1; }
    if (multi) printf("\n%s:\n", path);
    if (!pbin_is_pelf(buf, sz)) {
        fprintf(stderr, "pnm: %s: file format not recognized as PELF (size=%u bytes)\n", path, sz);
        free(buf);
        return 1;
    }
    PelfHeader hdr;
    memcpy(&hdr, buf, sizeof(hdr));
    uint32_t soff = hdr.code_off + hdr.code_size;
    if (soff + hdr.sym_count * sizeof(PelfSym) > sz) {
        fprintf(stderr, "pnm: %s: corrupted PELF symbol table\n", path);
        free(buf);
        return 1;
    }
    NmSym *list = hdr.sym_count ? (NmSym *)calloc(hdr.sym_count, sizeof(NmSym)) : NULL;
    size_t n = 0;
    for (uint32_t i = 0; i < hdr.sym_count; i++) {
        PelfSym sym;
        memcpy(&sym, buf + soff + i * sizeof(PelfSym), sizeof(PelfSym));
        char t = sym.flags ? 'T' : 't';
        if (opt_g && t != 'T') continue;
        if (opt_u) continue;
        snprintf(list[n].name, sizeof(list[n].name), "%s", sym.name);
        list[n].value = sym.value;
        list[n].type = t;
        n++;
    }
    if (n == 0) { fprintf(stderr, "pnm: %s: no symbols\n", path); }
    if (!opt_p && n > 1) qsort(list, n, sizeof(NmSym), opt_n ? cmp_num : cmp_alpha);
    for (size_t i = 0; i < n; i++) {
        if (opt_P) printf("%s %c %x 0\n", list[i].name, list[i].type, list[i].value);
        else       printf("%08x %c %s\n", list[i].value, list[i].type, list[i].name);
    }
    free(list);
    free(buf);
    return 0;
}

int main(int argc, char **argv) {
    int opt_n = 0, opt_g = 0, opt_p = 0, opt_P = 0, opt_u = 0;
    const char *files[64];
    int nf = 0;
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) { pnm_help(); return 0; }
        else if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0) {
            puts("GNU-compatible nm (ProOS pbin) 0.6.0");
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This program is free software; you may redistribute it under the terms of the GNU General Public License version 3 or (at your option) a later version.");
            puts("This program has absolutely no warranty.");
            return 0;
        }
        else if (strcmp(a, "-n") == 0 || strcmp(a, "--numeric-sort") == 0) opt_n = 1;
        else if (strcmp(a, "-g") == 0 || strcmp(a, "--extern-only") == 0) opt_g = 1;
        else if (strcmp(a, "-p") == 0 || strcmp(a, "--no-sort") == 0) opt_p = 1;
        else if (strcmp(a, "-P") == 0 || strcmp(a, "--portability") == 0) opt_P = 1;
        else if (strcmp(a, "-r") == 0 || strcmp(a, "--reverse-sort") == 0) g_rev = 1;
        else if (strcmp(a, "-u") == 0 || strcmp(a, "--undefined-only") == 0) opt_u = 1;
        else if (strcmp(a, "-a") == 0 || strcmp(a, "--debug-syms") == 0) continue;
        else if (a[0] == '-' && a[1] != '\0') { fprintf(stderr, "pnm: invalid option -- '%s'\n", a); return 1; }
        else if (nf < 64) files[nf++] = a;
    }
    if (nf == 0) { fprintf(stderr, "pnm: 'a.out': No such file\n"); return 1; }
    int rc = 0;
    for (int i = 0; i < nf; i++) rc |= dump_file(files[i], opt_n, opt_g, opt_p, opt_P, opt_u, nf > 1);
    return rc;
}
