#ifndef PPY3_H
#define PPY3_H

#include <stddef.h>

#define PPY3_VERSION "0.1.0"
#define MAX_VARS 256
#define MAX_FUNCS 64
#define MAX_PARAMS 8
#define MAX_LINES 2048
#define MAX_LIST 128

typedef enum {
    VAL_NONE = 0,
    VAL_BOOL,
    VAL_INT,
    VAL_STR,
    VAL_LIST
} ValKind;

typedef struct Val {
    ValKind kind;
    long ival;
    char *sval;
    struct Val *items;
    int len;
    int cap;
} Val;

typedef struct {
    char name[64];
    int indent;
    int start_line;
    int end_line;
    char params[MAX_PARAMS][64];
    int param_count;
} PyFunc;

typedef struct {
    char name[64];
    Val val;
} Var;

typedef struct {
    char *lines[MAX_LINES];
    int line_count;
    PyFunc funcs[MAX_FUNCS];
    int func_count;
} Program;

Val val_none(void);
Val val_bool(int b);
Val val_int(long v);
Val val_str(const char *s);
Val val_list(void);
Val val_copy(const Val *v);
void val_free(Val *v);
void val_list_push(Val *list, Val item);
int val_truthy(const Val *v);
void val_print(const Val *v);
const char *val_type_name(const Val *v);

int ppy3_run_source(const char *src, const char *filename);
void ppy3_repl(void);

#endif
