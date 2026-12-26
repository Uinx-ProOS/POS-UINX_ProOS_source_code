#include "runtime/ppath_join.h"
#include <stdio.h>
#include <string.h>

int ppath_join(const char *base, const char *rel, char *out, size_t cap) {
    if (!out || cap == 0 || !rel) return -1;
    if (rel[0] == '/' || !base || base[0] == '\0') {
        return snprintf(out, cap, "%s", rel);
    }
    size_t bl = strlen(base);
    if (bl > 0 && base[bl - 1] == '/') return snprintf(out, cap, "%s%s", base, rel);
    return snprintf(out, cap, "%s/%s", base, rel);
}
