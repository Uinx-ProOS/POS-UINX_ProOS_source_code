#include "libpro/pvec.h"
#include <stdlib.h>
#include <string.h>

void pstrbuf_init(pstrbuf_t *b) {
    if (!b) return;
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

void pstrbuf_free(pstrbuf_t *b) {
    if (!b) return;
    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

int pstrbuf_reserve(pstrbuf_t *b, size_t need) {
    if (!b) return -1;
    if (need + 1 <= b->cap) return 0;
    size_t ncap = b->cap ? b->cap : 64u;
    while (ncap < need + 1u) ncap *= 2u;
    char *nd = (char *)realloc(b->data, ncap);
    if (!nd) return -1;
    b->data = nd;
    b->cap = ncap;
    return 0;
}

int pstrbuf_append(pstrbuf_t *b, const char *s, size_t n) {
    if (!b || (!s && n > 0)) return -1;
    if (pstrbuf_reserve(b, b->len + n) != 0) return -1;
    if (n) memcpy(b->data + b->len, s, n);
    b->len += n;
    b->data[b->len] = '\0';
    return 0;
}

int pstrbuf_puts(pstrbuf_t *b, const char *s) {
    if (!s) return 0;
    return pstrbuf_append(b, s, strlen(s));
}
