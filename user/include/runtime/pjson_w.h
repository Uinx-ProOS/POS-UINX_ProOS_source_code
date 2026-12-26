#ifndef PROOS_RT_PJSON_W_H
#define PROOS_RT_PJSON_W_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    char  *buf;
    size_t cap;
    size_t len;
    int    need_comma;
    int    err;
} pjson_w_t;

void pjson_w_init(pjson_w_t *w, char *buf, size_t cap);
void pjson_w_obj_begin(pjson_w_t *w);
void pjson_w_obj_end(pjson_w_t *w);
void pjson_w_key(pjson_w_t *w, const char *key);
void pjson_w_str(pjson_w_t *w, const char *val);
void pjson_w_int(pjson_w_t *w, int64_t val);
void pjson_w_bool(pjson_w_t *w, int val);

#endif
