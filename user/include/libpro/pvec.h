#ifndef PROOS_LIBPRO_PVEC_H
#define PROOS_LIBPRO_PVEC_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    char  *data;
    size_t len;
    size_t cap;
} pstrbuf_t;

void pstrbuf_init(pstrbuf_t *b);
void pstrbuf_free(pstrbuf_t *b);
int  pstrbuf_reserve(pstrbuf_t *b, size_t need);
int  pstrbuf_append(pstrbuf_t *b, const char *s, size_t n);
int  pstrbuf_puts(pstrbuf_t *b, const char *s);

#endif
