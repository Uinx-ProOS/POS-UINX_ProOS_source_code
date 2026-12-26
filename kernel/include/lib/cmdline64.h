#ifndef PROOS_CMDLINE64_H
#define PROOS_CMDLINE64_H

int cmdline64_has_flag(const char *cmdline, const char *flag);
int cmdline64_get_kv(const char *cmdline, const char *key, char *out_val, int max_len);

#endif
