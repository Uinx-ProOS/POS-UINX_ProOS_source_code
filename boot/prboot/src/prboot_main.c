#include "../include/prboot.h"
#include <string.h>

int prboot_prepare_kernel(const void *img, size_t len, uint64_t mem_bytes, PrbootInfo64 *out) {
    if (!img || !out || len < sizeof(PrbootPelfHdr)) return -1;
    PrbootPelfHdr h;
    memcpy(&h, img, sizeof(h));
    if (h.magic != PELF_MAGIC_VAL) return -2;
    if (h.type != PELF_TYPE_KERN)  return -3;
    if (h.arch != 64u)             return -9; /* reject 32-bit OS kernels */
    if ((size_t)h.code_off > len || (size_t)h.code_size > len - (size_t)h.code_off) return -4;

    memset(out, 0, sizeof(*out));
    out->magic        = PRBOOT_MAGIC;
    out->version      = 1;
    out->mem_bytes    = mem_bytes;
    out->kernel_entry = (uint64_t)h.entry;
    out->kernel_size  = (uint64_t)h.code_size;
    out->cmdline_ptr  = 0;
    return 0;
}
