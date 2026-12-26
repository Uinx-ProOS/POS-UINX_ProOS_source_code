#include "utils2/hexdump_core.h"
#include <stdio.h>

int hexdump_format_line(uint64_t offset, const uint8_t *data, size_t len, char *out, size_t out_sz) {
    if (!out || out_sz < 80u) return -1;
    if (len > 16u) len = 16u;
    int pos = snprintf(out, out_sz, "%08llx  ", (unsigned long long)offset);
    for (size_t i = 0; i < 16u; i++) {
        if (i < len) pos += snprintf(out + pos, out_sz - (size_t)pos, "%02x ", data[i]);
        else pos += snprintf(out + pos, out_sz - (size_t)pos, "   ");
        if (i == 7u) pos += snprintf(out + pos, out_sz - (size_t)pos, " ");
    }
    pos += snprintf(out + pos, out_sz - (size_t)pos, " |");
    for (size_t i = 0; i < len; i++) {
        char ch = (data[i] >= 32 && data[i] < 127) ? (char)data[i] : '.';
        if ((size_t)pos + 2u < out_sz) out[pos++] = ch;
    }
    if ((size_t)pos + 2u < out_sz) { out[pos++] = '|'; out[pos] = '\0'; }
    return pos;
}
