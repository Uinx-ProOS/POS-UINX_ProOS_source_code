#ifndef PROOS_POSIX_TERM_LINE64_H
#define PROOS_POSIX_TERM_LINE64_H
#include <stddef.h>
typedef struct {
    char   buf[256];
    size_t len;
    int    ready;
} term_line64_t;
void term_line64_init(term_line64_t *t);
int  term_line64_feed(term_line64_t *t, char ch);
#endif
