#include "../include/pelf64.h"

static int p_streq(const char *a, const char *b) {
    while (*a && *b) { if (*a++ != *b++) return 0; }
    return *a == *b;
}

int pelf64_validate(const void *buf, uint64_t len, PelfHeader64 *out) {
    if (!buf || len < sizeof(PelfHeader64)) return -1;
    const PelfHeader64 *h = (const PelfHeader64 *)buf;
    if (h->magic != PELF_MAGIC_VAL) return -2;
    if (h->arch != 64u) return -9; /* 32-bit OS images rejected on Proel x86_64 */
    if ((uint64_t)h->code_off + (uint64_t)h->code_size > len) return -3;
    uint64_t sym_bytes = (uint64_t)h->sym_count * sizeof(PelfSym64);
    if ((uint64_t)h->code_off + (uint64_t)h->code_size + sym_bytes > len) return -4;
    if (out) *out = *h;
    return 0;
}

int pelf64_find_sym(const void *buf, uint64_t len, const char *name, uint64_t *out_val) {
    PelfHeader64 h;
    if (pelf64_validate(buf, len, &h) != 0 || !name) return -1;
    const uint8_t *base = (const uint8_t *)buf;
    uint64_t off = (uint64_t)h.code_off + (uint64_t)h.code_size;
    for (uint32_t i = 0; i < h.sym_count; i++) {
        const PelfSym64 *s = (const PelfSym64 *)(base + off + (uint64_t)i * sizeof(PelfSym64));
        if (p_streq(s->name, name)) {
            if (out_val) *out_val = (uint64_t)s->value;
            return 0;
        }
    }
    return -1;
}
