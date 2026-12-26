#include "runtime/pjson_w.h"
#include <stdio.h>

static void put_ch(pjson_w_t *w, char c) {
    if (w->err || w->len + 1u >= w->cap) { w->err = 1; return; }
    w->buf[w->len++] = c;
    w->buf[w->len] = '\0';
}

static void put_s(pjson_w_t *w, const char *s) {
    while (*s) put_ch(w, *s++);
}

static void maybe_comma(pjson_w_t *w) {
    if (w->need_comma) put_ch(w, ',');
    w->need_comma = 0;
}

void pjson_w_init(pjson_w_t *w, char *buf, size_t cap) {
    w->buf = buf; w->cap = cap; w->len = 0; w->need_comma = 0; w->err = 0;
    if (buf && cap) buf[0] = '\0';
}

void pjson_w_obj_begin(pjson_w_t *w) { maybe_comma(w); put_ch(w, '{'); }
void pjson_w_obj_end(pjson_w_t *w)   { put_ch(w, '}'); w->need_comma = 1; }

void pjson_w_key(pjson_w_t *w, const char *key) {
    maybe_comma(w);
    put_ch(w, '"'); put_s(w, key ? key : ""); put_s(w, "\":");
}

void pjson_w_str(pjson_w_t *w, const char *val) {
    put_ch(w, '"');
    for (const char *p = val ? val : ""; *p; p++) {
        if (*p == '"' || *p == '\\') { put_ch(w, '\\'); put_ch(w, *p); }
        else put_ch(w, *p);
    }
    put_ch(w, '"');
    w->need_comma = 1;
}

void pjson_w_int(pjson_w_t *w, int64_t val) {
    char tmp[32];
    snprintf(tmp, sizeof(tmp), "%lld", (long long)val);
    put_s(w, tmp);
    w->need_comma = 1;
}

void pjson_w_bool(pjson_w_t *w, int val) {
    put_s(w, val ? "true" : "false");
    w->need_comma = 1;
}
