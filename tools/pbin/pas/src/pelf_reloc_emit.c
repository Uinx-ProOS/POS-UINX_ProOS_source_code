/*
 * pelf_reloc_emit.c - PELF v2 relocation table emitter for pas
 * Copyright (C) 2026 ProOS Project (GPL-3.0-or-later)
 */
#include <stdio.h>
#include <string.h>
#include "pelf_reloc_emit.h"

static PelfReloc g_relocs[PAS_MAX_RELOCS];
static uint32_t  g_reloc_cnt = 0;

void pelf_reloc_reset(void) {
    g_reloc_cnt = 0;
}

int pelf_reloc_add(uint32_t offset, uint32_t type, int32_t addend, const char *sym) {
    if (g_reloc_cnt >= PAS_MAX_RELOCS || !sym) return -1;
    PelfReloc *r = &g_relocs[g_reloc_cnt++];
    r->offset = offset;
    r->type = type;
    r->addend = addend;
    memset(r->sym, 0, sizeof(r->sym));
    snprintf(r->sym, sizeof(r->sym), "%.31s", sym);
    return 0;
}

uint32_t pelf_reloc_count(void) { return g_reloc_cnt; }

int pelf_write_v2_file(const char *path, uint32_t type, uint32_t arch,
                       uint32_t entry, const uint8_t *code, uint32_t code_size,
                       const PelfSym *syms, uint32_t sym_count) {
    FILE *fp = fopen(path, "wb");
    if (!fp) return -1;
    PelfHeader hdr;
    hdr.magic     = PELF_MAGIC;
    hdr.version   = (g_reloc_cnt > 0) ? 2u : 1u;
    hdr.type      = type;
    hdr.arch      = arch;
    hdr.entry     = entry;
    hdr.code_off  = (uint32_t)sizeof(PelfHeader);
    hdr.code_size = code_size;
    hdr.sym_count = sym_count;
    fwrite(&hdr, 1, sizeof(hdr), fp);
    if (code && code_size > 0) fwrite(code, 1, code_size, fp);
    if (syms && sym_count > 0) fwrite(syms, sizeof(PelfSym), sym_count, fp);
    if (g_reloc_cnt > 0) {
        fwrite(&g_reloc_cnt, 4, 1, fp);
        fwrite(g_relocs, sizeof(PelfReloc), g_reloc_cnt, fp);
    }
    fclose(fp);
    return 0;
}
