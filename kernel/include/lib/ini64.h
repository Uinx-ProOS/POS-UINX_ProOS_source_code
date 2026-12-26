#ifndef PROOS_INI64_H
#define PROOS_INI64_H

int ini64_get(const char *text, const char *section, const char *key,
              char *out_val, int max_len);

#endif
