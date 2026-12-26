#include "posix/term_line64.h"
#include <string.h>

void term_line64_init(term_line64_t *t) { memset(t, 0, sizeof(*t)); }

int term_line64_feed(term_line64_t *t, char ch) {
    if (ch == '\b' || ch == 127) {
        if (t->len > 0) t->len--;
        t->buf[t->len] = '\0';
        return 0;
    }
    if (ch == '\n' || ch == '\r') {
        t->buf[t->len] = '\0';
        t->ready = 1;
        return 1;
    }
    if (t->len < sizeof(t->buf) - 1) {
        t->buf[t->len++] = ch;
        t->buf[t->len] = '\0';
    }
    return 0;
}
