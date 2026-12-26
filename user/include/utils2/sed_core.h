#ifndef PROOS_UTILS2_SED_CORE_H
#define PROOS_UTILS2_SED_CORE_H

#include <stddef.h>

int sed_subst(const char *line, const char *pat, const char *rep, int global, char *out, size_t out_sz);

#endif
