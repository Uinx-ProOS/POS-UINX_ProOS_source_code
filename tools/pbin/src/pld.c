/*
 * pld - ProOS GNU-compatible linker with PELF v2 relocation support
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "pbin.h"

#define MAX_OUT    (512 * 1024)
#define MAX_SYMS   2048
#define MAX_RELOCS 4096

static uint32_t align_up(uint32_t v, uint32_t a) {
    return (a > 1) ? ((v + a - 1) & ~(a - 1)) : v;
}

static int find_sym(const PelfSym *syms, uint32_t cnt, const char *name, int defined_only) {
    for (uint32_t i = 0; i < cnt; i++) {
        if (strcmp(syms[i].name, name) == 0) {
            if (defined_only && syms[i].flags == 2) continue;
            return (int)i;
        }
    }
    return -1;
}

static void write_u32_le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

static void write_u64_le(uint8_t *p, uint64_t v) {
    for (int i = 0; i < 8; i++) p[i] = (uint8_t)((v >> (i * 8)) & 0xFFu);
}

int main(int argc, char **argv) {
    const char *out_path = NULL;
    const char *entry_name = NULL;
    uint32_t base_addr = 0x1000;
    uint32_t align = 16;
    int out_pelf = 0;
    int allow_undef = 0;
    uint32_t pelf_type = PELF_TYPE_EXEC;
    const char *inputs[64];
    int in_count = 0;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--version") == 0 || strcmp(a, "-V") == 0 || strcmp(a, "-v") == 0) {
            puts("GNU-compatible ld (ProOS pbin) 0.7.0");
            puts("Copyright (C) 2026 ProOS Project.");
            puts("This program is free software; you may redistribute it under the terms of the GNU General Public License version 3 or (at your option) a later version.");
            puts("This program has absolutely no warranty.");
            return 0;
        } else if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            puts("Usage: pld [options] file...");
            puts("  -o FILE, --output=FILE   Set output file name");
            puts("  -f FMT, --oformat=FMT    Output format (bin|pelf)");
            puts("  -t TYPE                  PELF type (exec|shared|rel|kern)");
            puts("  -T ADDR, --script=ADDR   Base load address / script");
            puts("  -e SYM, --entry=SYM      Set start address symbol");
            puts("  -a ALIGN                 Section alignment");
            puts("  -r, --relocatable        Generate relocatable output (PELF v2)");
            puts("  -shared, -static, -s, -S, -L<dir>, -l<lib>");
            puts("  -h, --help               Print option help");
            puts("  -V, --version            Print version information");
            return 0;
        } else if (strncmp(a, "--oformat=", 10) == 0) {
            if (strcmp(a + 10, "pelf") == 0) out_pelf = 1;
            else if (strcmp(a + 10, "bin") == 0) out_pelf = 0;
        } else if (strncmp(a, "--output=", 9) == 0) {
            out_path = a + 9;
        } else if (strncmp(a, "--entry=", 8) == 0) {
            entry_name = a + 8;
        } else if (strcmp(a, "-shared") == 0) {
            out_pelf = 1; pelf_type = PELF_TYPE_SHARED; allow_undef = 1;
        } else if (strcmp(a, "-r") == 0 || strcmp(a, "--relocatable") == 0) {
            out_pelf = 1; pelf_type = PELF_TYPE_REL; allow_undef = 1;
        } else if (strcmp(a, "-static") == 0 || strcmp(a, "-s") == 0 || strcmp(a, "-S") == 0) {
            continue;
        } else if (strcmp(a, "-e") == 0 && i + 1 < argc) {
            entry_name = argv[++i];
        } else if ((strcmp(a, "-L") == 0 || strcmp(a, "-l") == 0) && i + 1 < argc) {
            i++; continue;
        } else if (strncmp(a, "-L", 2) == 0 || strncmp(a, "-l", 2) == 0) {
            continue;
        } else if (strcmp(a, "-o") == 0 && i + 1 < argc) {
            out_path = argv[++i];
        } else if (strcmp(a, "-T") == 0 && i + 1 < argc) {
            base_addr = (uint32_t)strtoul(argv[++i], NULL, 0);
        } else if (strcmp(a, "-a") == 0 && i + 1 < argc) {
            align = (uint32_t)strtoul(argv[++i], NULL, 0);
        } else if (strcmp(a, "-f") == 0 && i + 1 < argc) {
            const char *f = argv[++i];
            if (strcmp(f, "pelf") == 0) out_pelf = 1;
            else if (strcmp(f, "bin") == 0) out_pelf = 0;
        } else if (strcmp(a, "-t") == 0 && i + 1 < argc) {
            const char *t = argv[++i];
            if (strcmp(t, "exec") == 0)        pelf_type = PELF_TYPE_EXEC;
            else if (strcmp(t, "shared") == 0) { pelf_type = PELF_TYPE_SHARED; allow_undef = 1; }
            else if (strcmp(t, "rel") == 0)    { pelf_type = PELF_TYPE_REL; allow_undef = 1; }
            else if (strcmp(t, "kern") == 0)   pelf_type = PELF_TYPE_KERN;
        } else if (a[0] == '-' && a[1] != '\0') {
            fprintf(stderr, "pld: unrecognized option '%s'\npld: use the --help option for usage information\n", a);
            return 1;
        } else if (in_count < 64) {
            inputs[in_count++] = a;
        }
    }

    if (!out_path || in_count == 0) {
        fprintf(stderr, "pld: no input files\n");
        return 1;
    }

    uint8_t *out = (uint8_t *)calloc(1, MAX_OUT);
    PelfSym *syms = (PelfSym *)calloc(MAX_SYMS, sizeof(PelfSym));
    PelfReloc *relocs = (PelfReloc *)calloc(MAX_RELOCS, sizeof(PelfReloc));
    if (!out || !syms || !relocs) {
        fprintf(stderr, "pld: out of memory\n");
        free(out); free(syms); free(relocs);
        return 1;
    }

    uint32_t cur = 0, sym_cnt = 0, reloc_cnt = 0;
    int link_err = 0;

    for (int i = 0; i < in_count; i++) {
        uint32_t sz = 0;
        uint8_t *buf = pbin_read_file(inputs[i], &sz);
        if (!buf) { free(out); free(syms); free(relocs); return 1; }

        if (i > 0) cur = align_up(cur, align);
        const uint8_t *code = buf;
        uint32_t code_sz = sz;
        const char *kind = "FLAT";

        if (pbin_is_pelf(buf, sz)) {
            PelfHeader hdr;
            memcpy(&hdr, buf, sizeof(hdr));
            if (hdr.code_off + hdr.code_size > sz) {
                fprintf(stderr, "pld: corrupted PELF: %s\n", inputs[i]);
                free(buf); free(out); free(syms); free(relocs); return 1;
            }
            code = buf + hdr.code_off;
            code_sz = hdr.code_size;
            kind = (hdr.version >= 2) ? "PELF2" : "PELF";

            uint32_t soff = hdr.code_off + hdr.code_size;
            for (uint32_t s = 0; s < hdr.sym_count && sym_cnt < MAX_SYMS; s++) {
                if (soff + (s + 1) * (uint32_t)sizeof(PelfSym) > sz) break;
                PelfSym ps;
                memcpy(&ps, buf + soff + s * sizeof(PelfSym), sizeof(PelfSym));
                if (ps.flags != 2) {
                    if (ps.flags == 1) {
                        int dup = find_sym(syms, sym_cnt, ps.name, 1);
                        if (dup >= 0 && syms[dup].flags == 1) {
                            fprintf(stderr, "pld: %s: multiple definition of '%s'\n", inputs[i], ps.name);
                            link_err = 1;
                        }
                    }
                    ps.value += cur;
                    syms[sym_cnt++] = ps;
                }
            }

            if (hdr.version >= 2) {
                uint32_t roff = soff + hdr.sym_count * (uint32_t)sizeof(PelfSym);
                if (roff + 4 <= sz) {
                    uint32_t rc = 0;
                    memcpy(&rc, buf + roff, 4);
                    roff += 4;
                    for (uint32_t r = 0; r < rc && reloc_cnt < MAX_RELOCS; r++) {
                        if (roff + (r + 1) * (uint32_t)sizeof(PelfReloc) > sz) break;
                        PelfReloc pr;
                        memcpy(&pr, buf + roff + r * sizeof(PelfReloc), sizeof(PelfReloc));
                        pr.offset += cur;
                        relocs[reloc_cnt++] = pr;
                    }
                }
            }
        } else if (pbin_is_pob(buf, sz)) {
            PobHeader hdr;
            memcpy(&hdr, buf, sizeof(hdr));
            code = buf + sizeof(PobHeader);
            code_sz = hdr.code_size;
            kind = "POB1";
        }

        if (cur + code_sz > MAX_OUT) {
            fprintf(stderr, "pld: output too large\n");
            free(buf); free(out); free(syms); free(relocs); return 1;
        }
        memcpy(out + cur, code, code_sz);
        printf("pld: [%s] %-24s @ 0x%08x (%u bytes)\n", kind, inputs[i], base_addr + cur, code_sz);
        cur += code_sz;
        free(buf);
    }

    uint32_t applied = 0;
    if (pelf_type != PELF_TYPE_REL) {
        for (uint32_t r = 0; r < reloc_cnt; r++) {
            const PelfReloc *pr = &relocs[r];
            int idx = find_sym(syms, sym_cnt, pr->sym, 1);
            if (idx < 0) {
                if (!allow_undef) {
                    fprintf(stderr, "pld: undefined reference to '%s'\n", pr->sym);
                    link_err = 1;
                }
                continue;
            }
            uint32_t sym_off = syms[idx].value;
            if (pr->type == PELF_RELOC_REL32 && pr->offset + 4 <= cur) {
                int32_t disp = (int32_t)((int64_t)sym_off + pr->addend - ((int64_t)pr->offset + 4));
                write_u32_le(out + pr->offset, (uint32_t)disp);
                applied++;
            } else if (pr->type == PELF_RELOC_ABS32 && pr->offset + 4 <= cur) {
                uint32_t val = (uint32_t)((int64_t)base_addr + sym_off + pr->addend);
                write_u32_le(out + pr->offset, val);
                applied++;
            } else if (pr->type == PELF_RELOC_ABS64 && pr->offset + 8 <= cur) {
                uint64_t val = (uint64_t)((int64_t)base_addr + sym_off + pr->addend);
                write_u64_le(out + pr->offset, val);
                applied++;
            }
        }
    }

    if (link_err) {
        free(out); free(syms); free(relocs);
        return 1;
    }

    uint32_t entry_addr = base_addr;
    if (entry_name) {
        int ei = find_sym(syms, sym_cnt, entry_name, 1);
        if (ei >= 0) entry_addr = base_addr + syms[ei].value;
    } else {
        int ei = find_sym(syms, sym_cnt, "_start", 1);
        if (ei < 0) ei = find_sym(syms, sym_cnt, "main", 1);
        if (ei >= 0) entry_addr = base_addr + syms[ei].value;
    }

    if (out_pelf) {
        FILE *fp = fopen(out_path, "wb");
        if (!fp) { perror(out_path); free(out); free(syms); free(relocs); return 1; }
        int emit_relocs = (pelf_type == PELF_TYPE_REL && reloc_cnt > 0);
        PelfHeader hdr;
        hdr.magic     = PELF_MAGIC;
        hdr.version   = emit_relocs ? 2u : 1u;
        hdr.type      = pelf_type;
        hdr.arch      = 64;
        hdr.entry     = entry_addr;
        hdr.code_off  = (uint32_t)sizeof(PelfHeader);
        hdr.code_size = cur;
        hdr.sym_count = sym_cnt;
        fwrite(&hdr, 1, sizeof(hdr), fp);
        fwrite(out, 1, cur, fp);
        if (sym_cnt > 0) fwrite(syms, sizeof(PelfSym), sym_cnt, fp);
        if (emit_relocs) {
            fwrite(&reloc_cnt, 4, 1, fp);
            fwrite(relocs, sizeof(PelfReloc), reloc_cnt, fp);
        }
        fclose(fp);
        printf("pld: linked PELF/%s (%u bytes code, %u syms, %u relocs applied) -> %s (entry=0x%08x)\n",
               pelf_type_name(pelf_type), cur, sym_cnt, applied, out_path, entry_addr);
    } else {
        if (!pbin_write_file(out_path, out, cur)) { free(out); free(syms); free(relocs); return 1; }
        printf("pld: linked %u bytes (%u relocs applied) -> %s (base=0x%08x, entry=0x%08x)\n",
               cur, applied, out_path, base_addr, entry_addr);
    }

    free(out); free(syms); free(relocs);
    return 0;
}
