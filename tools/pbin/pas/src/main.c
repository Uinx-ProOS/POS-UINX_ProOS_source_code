#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pas.h"
#include "symtab.h"
#include "pelf.h"

AsmState g_asm;

static void run_pass(const char *path, int p, int default_bits) {
    FILE *fp = fopen(path, "r");
    if (!fp) { perror(path); exit(1); }
    g_asm.pass = p;
    g_asm.pc = 0;
    g_asm.org_addr = 0;
    g_asm.bits = default_bits;
    g_asm.line_no = 0;
    char buf[MAX_LINE];
    while (fgets(buf, sizeof(buf), fp)) {
        g_asm.line_no++;
        parse_line(buf);
    }
    fclose(fp);
}

static void write_pelf(const char *path, uint32_t type) {
    FILE *out = fopen(path, "wb");
    if (!out) { perror(path); exit(1); }

    uint32_t exp_count = 0;
    for (int i = 0; i < sym_count(); i++) {
        const char *name = NULL; uint32_t addr = 0;
        sym_get(i, &name, &addr);
        if (name[0] != '.') exp_count++;
    }

    uint32_t entry = g_asm.org_addr;
    if (!sym_find("_start", &entry)) sym_find("main", &entry);

    PelfHeader hdr;
    hdr.magic     = PELF_MAGIC;
    hdr.version   = 1;
    hdr.type      = type;
    hdr.arch      = (uint32_t)g_asm.bits;
    hdr.entry     = entry;
    hdr.code_off  = (uint32_t)sizeof(PelfHeader);
    hdr.code_size = g_asm.out_len;
    hdr.sym_count = exp_count;

    fwrite(&hdr, 1, sizeof(hdr), out);
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);

    for (int i = 0; i < sym_count(); i++) {
        const char *name = NULL; uint32_t addr = 0;
        sym_get(i, &name, &addr);
        if (name[0] == '.') continue;
        PelfSym sym;
        memset(&sym, 0, sizeof(sym));
        snprintf(sym.name, sizeof(sym.name), "%.31s", name);
        sym.value = addr;
        sym.flags = 1; /* global */
        fwrite(&sym, 1, sizeof(sym), out);
    }
    fclose(out);
    printf("pas: assembled PELF (%u bytes code, %u syms, %d-bit) -> %s\n",
           g_asm.out_len, exp_count, g_asm.bits, path);
}

int main(int argc, char **argv) {
    uint32_t pelf_type = 0;
    int default_bits = 64;
    const char *in_path = NULL;
    const char *out_path = NULL;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0 || strcmp(a, "-v") == 0) {
            puts("GNU assembler (ProOS pas) 0.7.0");
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This program is free software; you may redistribute it under the terms of the GNU General Public License version 3 or (at your option) a later version.");
            return 0;
        } else if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            puts("Usage: pas [--mode=ARCH] [--target=TRIPLE] [-f FMT] <input.asm> <output>");
            return 0;
        } else if (strncmp(a, "--mode=", 7) == 0) {
            const char *m = a + 7;
            if (strcmp(m, "i8086") == 0) default_bits = 16;
            else if (strcmp(m, "i386") == 0 || strcmp(m, "i686") == 0) default_bits = 32;
            else default_bits = 64;
        } else if (strncmp(a, "--target=", 9) == 0) {
            if (strstr(a + 9, "pelf") != NULL && pelf_type == 0) pelf_type = PELF_TYPE_EXEC;
        } else if (strcmp(a, "-f") == 0 && i + 1 < argc) {
            const char *fmt = argv[++i];
            if (strcmp(fmt, "pelf") == 0 || strcmp(fmt, "exec") == 0) pelf_type = PELF_TYPE_EXEC;
            else if (strcmp(fmt, "shared") == 0) pelf_type = PELF_TYPE_SHARED;
            else if (strcmp(fmt, "rel") == 0)    pelf_type = PELF_TYPE_REL;
            else if (strcmp(fmt, "kern") == 0)   pelf_type = PELF_TYPE_KERN;
            else if (strcmp(fmt, "bin") == 0)    pelf_type = 0;
            else { fprintf(stderr, "pas: unknown format: %s\n", fmt); return 1; }
        } else if (!in_path) in_path = a;
        else if (!out_path) out_path = a;
    }

    if (!in_path || !out_path) {
        fprintf(stderr, "pas: fatal error: no input files\nTry 'pas --help' for more information.\n");
        return 1;
    }

    sym_reset();
    g_asm.out_len = 0;
    run_pass(in_path, 1, default_bits);
    run_pass(in_path, 2, default_bits);

    if (pelf_type != 0) {
        write_pelf(out_path, pelf_type);
        return 0;
    }

    FILE *out = fopen(out_path, "wb");
    if (!out) { perror(out_path); return 1; }
    fwrite(g_asm.outbuf, 1, g_asm.out_len, out);
    fclose(out);
    printf("pas: assembled %u bytes -> %s\n", g_asm.out_len, out_path);
    return 0;
}
