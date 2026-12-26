#ifndef PROOS_LIBPRO_PSTR_H
#define PROOS_LIBPRO_PSTR_H

#include <stddef.h>

size_t pstr_copy(char *dst, size_t dst_sz, const char *src);
char  *pstr_trim(char *s);
int    pstr_starts_with(const char *s, const char *prefix);
int    pstr_ends_with(const char *s, const char *suffix);
void   pstr_to_lower(char *s);

#endif
