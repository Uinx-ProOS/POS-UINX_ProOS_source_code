#include "libpro/pcsv.h"

int pcsv_split_line(const char *line, char fields[][64], int max_fields) {
    if (!line || !fields || max_fields <= 0) return 0;
    int fc = 0;
    const char *p = line;
    while (fc < max_fields) {
        size_t n = 0;
        int quoted = (*p == '"');
        if (quoted) p++;
        while (*p) {
            if (quoted) {
                if (*p == '"' && p[1] == '"') {
                    if (n < 63) fields[fc][n++] = '"';
                    p += 2;
                } else if (*p == '"') {
                    p++;
                    break;
                } else {
                    if (n < 63) fields[fc][n++] = *p;
                    p++;
                }
            } else {
                if (*p == ',' || *p == '\n' || *p == '\r') break;
                if (n < 63) fields[fc][n++] = *p;
                p++;
            }
        }
        fields[fc][n] = '\0';
        fc++;
        if (*p == ',') { p++; continue; }
        break;
    }
    return fc;
}
