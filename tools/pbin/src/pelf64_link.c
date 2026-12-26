#include "pelf64_link.h"
#include <string.h>

void pelf_link_init(pelf_linker_t *lk, uint64_t base_addr) {
    memset(lk, 0, sizeof(*lk));
    lk->base_addr = base_addr;
}

int pelf_link_add_bytes(pelf_linker_t *lk, const void *bytes, uint32_t len, uint32_t *out_off) {
    if (!lk || !bytes || lk->code_len + len > PELF_LINK_CODE_MAX) return -1;
    if (out_off) *out_off = lk->code_len;
    memcpy(lk->code + lk->code_len, bytes, len);
    lk->code_len += len;
    return 0;
}

int pelf_link_add_sym(pelf_linker_t *lk, const char *name, uint64_t offset, int is_global) {
    if (!lk || !name || lk->nsyms >= PELF_LINK_MAX_SYMS) return -1;
    for (int i = 0; i < lk->nsyms; i++) {
        if (strcmp(lk->syms[i].name, name) == 0 && lk->syms[i].defined) {
            return -2; /* duplicate symbol */
        }
    }
    pelf_link_sym_t *s = &lk->syms[lk->nsyms++];
    strncpy(s->name, name, sizeof(s->name) - 1);
    s->addr = lk->base_addr + offset;
    s->defined = 1;
    s->is_global = is_global;
    return 0;
}

int pelf_link_add_reloc(pelf_linker_t *lk, uint32_t offset, pelf_rtype_t type,
                        const char *sym_name, int64_t addend) {
    if (!lk || !sym_name || lk->nrelocs >= PELF_LINK_MAX_RELOCS) return -1;
    pelf_link_reloc_t *r = &lk->relocs[lk->nrelocs++];
    r->offset = offset;
    r->type = type;
    r->addend = addend;
    strncpy(r->sym_name, sym_name, sizeof(r->sym_name) - 1);
    return 0;
}

static int find_sym_addr(const pelf_linker_t *lk, const char *name, uint64_t *out) {
    for (int i = 0; i < lk->nsyms; i++) {
        if (lk->syms[i].defined && strcmp(lk->syms[i].name, name) == 0) {
            *out = lk->syms[i].addr;
            return 0;
        }
    }
    return -1;
}

int pelf_link_resolve(pelf_linker_t *lk) {
    if (!lk) return -1;
    for (int i = 0; i < lk->nrelocs; i++) {
        const pelf_link_reloc_t *r = &lk->relocs[i];
        uint64_t S = 0;
        if (find_sym_addr(lk, r->sym_name, &S) != 0) return -2; /* undefined */
        uint64_t P = lk->base_addr + r->offset;
        if (r->type == PELF_R_ABS32) {
            if (r->offset + 4u > lk->code_len) return -3;
            uint32_t val = (uint32_t)((int64_t)S + r->addend);
            memcpy(lk->code + r->offset, &val, 4);
        } else if (r->type == PELF_R_REL32) {
            if (r->offset + 4u > lk->code_len) return -3;
            int32_t val = (int32_t)((int64_t)S + r->addend - (int64_t)P);
            memcpy(lk->code + r->offset, &val, 4);
        } else if (r->type == PELF_R_ABS64) {
            if (r->offset + 8u > lk->code_len) return -3;
            uint64_t val = (uint64_t)((int64_t)S + r->addend);
            memcpy(lk->code + r->offset, &val, 8);
        }
    }
    return 0;
}
