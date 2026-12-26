#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ppy3.h"

static char *xstrdup(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (!p) { fprintf(stderr, "ppy3: out of memory\n"); exit(1); }
    memcpy(p, s, n);
    return p;
}

Val val_none(void) {
    Val v; memset(&v, 0, sizeof(v)); v.kind = VAL_NONE; return v;
}

Val val_bool(int b) {
    Val v; memset(&v, 0, sizeof(v)); v.kind = VAL_BOOL; v.ival = b ? 1 : 0; return v;
}

Val val_int(long n) {
    Val v; memset(&v, 0, sizeof(v)); v.kind = VAL_INT; v.ival = n; return v;
}

Val val_str(const char *s) {
    Val v; memset(&v, 0, sizeof(v)); v.kind = VAL_STR; v.sval = xstrdup(s ? s : ""); return v;
}

Val val_list(void) {
    Val v; memset(&v, 0, sizeof(v)); v.kind = VAL_LIST;
    v.cap = 8;
    v.items = (Val *)calloc((size_t)v.cap, sizeof(Val));
    return v;
}

Val val_copy(const Val *v) {
    if (!v) return val_none();
    if (v->kind == VAL_STR) return val_str(v->sval);
    if (v->kind == VAL_LIST) {
        Val out = val_list();
        for (int i = 0; i < v->len; i++) val_list_push(&out, val_copy(&v->items[i]));
        return out;
    }
    return *v;
}

void val_free(Val *v) {
    if (!v) return;
    if (v->kind == VAL_STR && v->sval) { free(v->sval); v->sval = NULL; }
    else if (v->kind == VAL_LIST && v->items) {
        for (int i = 0; i < v->len; i++) val_free(&v->items[i]);
        free(v->items);
        v->items = NULL;
        v->len = v->cap = 0;
    }
    v->kind = VAL_NONE;
}

void val_list_push(Val *list, Val item) {
    if (list->len >= list->cap) {
        int ncap = list->cap ? list->cap * 2 : 8;
        list->items = (Val *)realloc(list->items, (size_t)ncap * sizeof(Val));
        list->cap = ncap;
    }
    list->items[list->len++] = item;
}

int val_truthy(const Val *v) {
    switch (v->kind) {
        case VAL_NONE: return 0;
        case VAL_BOOL:
        case VAL_INT:  return v->ival != 0;
        case VAL_STR:  return v->sval && v->sval[0] != '\0';
        case VAL_LIST: return v->len > 0;
    }
    return 0;
}

void val_print(const Val *v) {
    switch (v->kind) {
        case VAL_NONE: printf("None"); break;
        case VAL_BOOL: printf("%s", v->ival ? "True" : "False"); break;
        case VAL_INT:  printf("%ld", v->ival); break;
        case VAL_STR:  printf("%s", v->sval ? v->sval : ""); break;
        case VAL_LIST:
            printf("[");
            for (int i = 0; i < v->len; i++) {
                if (i > 0) printf(", ");
                if (v->items[i].kind == VAL_STR) printf("'%s'", v->items[i].sval);
                else val_print(&v->items[i]);
            }
            printf("]");
            break;
    }
}

const char *val_type_name(const Val *v) {
    switch (v->kind) {
        case VAL_NONE: return "<class 'NoneType'>";
        case VAL_BOOL: return "<class 'bool'>";
        case VAL_INT:  return "<class 'int'>";
        case VAL_STR:  return "<class 'str'>";
        case VAL_LIST: return "<class 'list'>";
    }
    return "<class 'unknown'>";
}
