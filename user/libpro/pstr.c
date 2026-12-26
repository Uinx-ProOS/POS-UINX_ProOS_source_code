#include "libpro/pstr.h"
#include <ctype.h>
#include <string.h>

size_t pstr_copy(char *dst, size_t dst_sz, const char *src) {
    if (!dst || dst_sz == 0) return 0;
    if (!src) { dst[0] = '\0'; return 0; }
    size_t n = strlen(src);
    if (n >= dst_sz) n = dst_sz - 1u;
    memcpy(dst, src, n);
    dst[n] = '\0';
    return n;
}

char *pstr_trim(char *s) {
    if (!s) return NULL;
    while (*s && isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    return s;
}

int pstr_starts_with(const char *s, const char *prefix) {
    if (!s || !prefix) return 0;
    size_t pl = strlen(prefix);
    return strncmp(s, prefix, pl) == 0;
}

int pstr_ends_with(const char *s, const char *suffix) {
    if (!s || !suffix) return 0;
    size_t sl = strlen(s), xl = strlen(suffix);
    if (xl > sl) return 0;
    return strcmp(s + (sl - xl), suffix) == 0;
}

void pstr_to_lower(char *s) {
    if (!s) return;
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}
