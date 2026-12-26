#include "../include/proel_pelf.h"
#include <string.h>

int proel_pelf_validate(const void *buf, size_t len, ProelPelfHeader *out) {
    if (!buf || len < sizeof(ProelPelfHeader)) return -1;
    ProelPelfHeader h;
    memcpy(&h, buf, sizeof(h));
    if (h.magic != PROEL_PELF_MAGIC) return -2;
    if (h.arch != 64u) return -9; /* 32-bit OS images rejected */
    if ((size_t)h.code_off > len || (size_t)h.code_size > len - (size_t)h.code_off) return -3;
    size_t sym_bytes = (size_t)h.sym_count * sizeof(ProelPelfSym);
    size_t after_code = (size_t)h.code_off + (size_t)h.code_size;
    if (h.sym_count > 0 && (after_code > len || sym_bytes > len - after_code)) return -4;
    if (out) *out = h;
    return 0;
}
