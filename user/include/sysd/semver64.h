#ifndef PROOS_SYSD_SEMVER64_H
#define PROOS_SYSD_SEMVER64_H

#include <stdint.h>

typedef struct {
    uint32_t major;
    uint32_t minor;
    uint32_t patch;
} semver64_t;

int semver64_parse(const char *s, semver64_t *out);
int semver64_cmp(const semver64_t *a, const semver64_t *b);

#endif
