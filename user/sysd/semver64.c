#include "sysd/semver64.h"
#include <stdlib.h>

int semver64_parse(const char *s, semver64_t *out) {
    if (!s || !out) return -1;
    char *e = NULL;
    unsigned long a = strtoul(s, &e, 10);
    if (e == s || *e != '.') return -1;
    const char *p = e + 1;
    unsigned long b = strtoul(p, &e, 10);
    if (e == p || *e != '.') return -1;
    p = e + 1;
    unsigned long c = strtoul(p, &e, 10);
    if (e == p) return -1;
    out->major = (uint32_t)a;
    out->minor = (uint32_t)b;
    out->patch = (uint32_t)c;
    return 0;
}

int semver64_cmp(const semver64_t *a, const semver64_t *b) {
    if (a->major != b->major) return (a->major < b->major) ? -1 : 1;
    if (a->minor != b->minor) return (a->minor < b->minor) ? -1 : 1;
    if (a->patch != b->patch) return (a->patch < b->patch) ? -1 : 1;
    return 0;
}
