#ifndef PROOS_UTILS2_CUT_CORE_H
#define PROOS_UTILS2_CUT_CORE_H

#include <stddef.h>

int cut_field(const char *line, char delim, int field_1based, char *out, size_t out_sz);

#endif
