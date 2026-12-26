#ifndef PROOS_PASSWD64_H
#define PROOS_PASSWD64_H

#include <stdint.h>

typedef struct {
    char     name[32];
    uint32_t uid;
    uint32_t gid;
    char     home[64];
    char     shell[64];
} passwd_entry_t;

int passwd64_parse_line(const char *line, passwd_entry_t *out);

#endif
