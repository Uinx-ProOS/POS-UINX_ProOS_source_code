#include "runtime/pfnmatch.h"
#include <stddef.h>

int pfnmatch(const char *pat, const char *str) {
    if (!pat || !str) return 0;
    const char *p = pat, *s = str, *star = NULL, *ss = NULL;
    while (*s) {
        if (*p == '?' || *p == *s) { p++; s++; }
        else if (*p == '*') { star = p++; ss = s; }
        else if (star) { p = star + 1; s = ++ss; }
        else return 0;
    }
    while (*p == '*') p++;
    return *p == '\0';
}
