#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pbin.h"

#define POBJDUMP_VERSION "0.5.0-x64-gnu"

static void pobjdump_help(void) {
    puts("Usage: pobjdump <option(s)> <file(s)>");
    puts(" Display information from object <file(s)> (PELF or raw binary).");
    puts("  -f, --file-headers     Display the contents of the overall file header");
    puts("  -h, --section-headers  Display the contents of the section headers");
    puts("  -t, --syms             Display the contents of the symbol table(s)");
    puts("  -s, --full-contents    Display the full contents of all sections requested");
    puts("  -d, --disassemble      Display hex dump / instruction stream");
    puts("  -x, --all-headers      Display the contents of all headers");
    puts("  -n <bytes>             Limit hex dump to <bytes>");
    puts("  -H, --help             Display this information");
    puts("  -V, --version          Display this program's version number");
}

static void hexdump(const uint8_t *data, uint32_t sz, uint32_t limit) {
    uint32_t n = (limit && limit < sz) ? limit : sz;
    for (uint32_t i = 0; i < n; i += 16) {
        printf(" %04x ", i);
        for (uint32_t j = 0; j < 16; j++) {
            if (i + j < n) printf("%02x ", data[i + j]);
            else           printf("   ");
        }
        printf(" |");
        for (uint32_t j = 0; j < 16 && i + j < n; j++) {
            unsigned char c = data[i + j];
            putchar(isprint(c) ? c : '.');
        }
        puts("|");
    }
}

int main(int argc, char **argv) {
    int opt_f = 0, opt_h = 0, opt_t = 0, opt_s = 0, opt_d = 0;
    uint32_t limit = 64;
    const char *path = NULL;
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--help") == 0 || strcmp(a, "-H") == 0) { pobjdump_help(); return 0; }
        else if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0) {
            puts("GNU-compatible objdump (ProOS pbin) 0.6.0");
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This program is free software; you may redistribute it under the terms of the GNU General Public License version 3 or (at your option) a later version.");
            puts("This program has absolutely no warranty.");
            return 0;
        }
        else if (strcmp(a, "-f") == 0 || strcmp(a, "--file-headers") == 0) opt_f = 1;
        else if (strcmp(a, "-h") == 0 || strcmp(a, "--section-headers") == 0) opt_h = 1;
        else if (strcmp(a, "-t") == 0 || strcmp(a, "--syms") == 0) opt_t = 1;
        else if (strcmp(a, "-s") == 0 || strcmp(a, "--full-contents") == 0) { opt_s = 1; limit = 0; }
        else if (strcmp(a, "-d") == 0 || strcmp(a, "--disassemble") == 0) opt_d = 1;
        else if (strcmp(a, "-x") == 0 || strcmp(a, "--all-headers") == 0) opt_f = opt_h = opt_t = 1;
        else if (strcmp(a, "-n") == 0 && i + 1 < argc) limit = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (a[0] == '-' && a[1] != '\0') { fprintf(stderr, "pobjdump: invalid option -- '%s'\n", a); return 1; }
        else path = a;
    }
    if (!path) { fprintf(stderr, "pobjdump: 'a.out': No such file\n"); return 1; }
    if (!opt_f && !opt_h && !opt_t && !opt_s && !opt_d) opt_f = opt_d = 1;

    uint32_t sz = 0;
    uint8_t *buf = pbin_read_file(path, &sz);
    if (!buf) { fprintf(stderr, "pobjdump: '%s': No such file\n", path); return 1; }

    const uint8_t *data = buf;
    uint32_t data_sz = sz;
    if (pbin_is_pelf(buf, sz)) {
        PelfHeader hdr;
        memcpy(&hdr, buf, sizeof(hdr));
        if (opt_f) {
            printf("\n%s:     file format pelf%u-x86-64\n", path, hdr.arch);
            printf("architecture: i386:x86-64, type: %s, version: %u\n", pelf_type_name(hdr.type), hdr.version);
            printf("start address 0x%016x\n", hdr.entry);
        }
        if (opt_h) {
            puts("\nSections:");
            puts("Idx Name          Size      File off");
            printf("  0 .text         %08x  %08x\n", hdr.code_size, hdr.code_off);
            printf("  1 .symtab       %08x  %08x\n", (uint32_t)(hdr.sym_count * sizeof(PelfSym)), hdr.code_off + hdr.code_size);
        }
        if (opt_t) {
            puts("\nSYMBOL TABLE:");
            uint32_t soff = hdr.code_off + hdr.code_size;
            for (uint32_t i = 0; i < hdr.sym_count && soff + (i + 1) * sizeof(PelfSym) <= sz; i++) {
                PelfSym sym;
                memcpy(&sym, buf + soff + i * sizeof(PelfSym), sizeof(PelfSym));
                printf("%08x %c .text\t%s\n", sym.value, sym.flags ? 'g' : 'l', sym.name);
            }
        }
        if (hdr.code_off <= sz && hdr.code_off + hdr.code_size <= sz) {
            data = buf + hdr.code_off;
            data_sz = hdr.code_size;
        }
    } else if (opt_f) {
        printf("\n%s:     file format binary (%u bytes)\n", path, sz);
    }
    if (opt_s || opt_d) {
        puts("\nContents of section .text:");
        hexdump(data, data_sz, opt_s ? 0 : limit);
    }
    free(buf);
    return 0;
}
