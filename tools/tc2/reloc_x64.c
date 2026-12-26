#include "tc2/reloc_x64.h"
#include <string.h>

int reloc_x64_apply(uint8_t *sec, size_t sec_sz, uint64_t sec_vaddr,
                    uint64_t offset, uint32_t type, uint64_t sym_val, int64_t addend) {
    uint64_t place = sec_vaddr + offset;
    if (type == R_X86_64_NONE) return 0;
    if (type == R_X86_64_64) {
        if (offset + 8 > sec_sz) return -1;
        uint64_t v = sym_val + (uint64_t)addend;
        memcpy(sec + offset, &v, 8);
        return 0;
    }
    if (type == R_X86_64_PC32) {
        if (offset + 4 > sec_sz) return -1;
        int32_t v = (int32_t)((int64_t)sym_val + addend - (int64_t)place);
        memcpy(sec + offset, &v, 4);
        return 0;
    }
    if (type == R_X86_64_32 || type == R_X86_64_32S) {
        if (offset + 4 > sec_sz) return -1;
        uint32_t v = (uint32_t)(sym_val + (uint64_t)addend);
        memcpy(sec + offset, &v, 4);
        return 0;
    }
    return -2;
}
