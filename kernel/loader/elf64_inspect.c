#include "loader/elf64_inspect.h"

static uint16_t rd16(const uint8_t *p) { return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8)); }
static uint64_t rd64(const uint8_t *p) {
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) v |= ((uint64_t)p[i]) << (i * 8);
    return v;
}

int elf64_inspect(const uint8_t *data, size_t len, elf64_summary_t *out) {
    if (!data || len < 64 || !out) return -1;
    if (data[0] != 0x7F || data[1] != 'E' || data[2] != 'L' || data[3] != 'F') return -2;
    if (data[4] != 2 || data[5] != 1) return -3; /* ELF64 little-endian */
    out->type    = rd16(data + 16);
    out->machine = rd16(data + 18);
    out->entry   = rd64(data + 24);
    out->phnum   = rd16(data + 56);
    out->shnum   = rd16(data + 60);
    return 0;
}
