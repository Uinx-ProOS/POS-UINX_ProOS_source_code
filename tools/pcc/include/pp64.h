#ifndef PROOS_PP64_H
#define PROOS_PP64_H

#define PP64_MAX_MACROS 128
#define PP64_MAX_DEPTH  16

typedef struct {
    char name[64];
    char value[256];
    int  active;
} pp64_macro_t;

typedef struct {
    pp64_macro_t macros[PP64_MAX_MACROS];
    int          count;
    int          if_stack[PP64_MAX_DEPTH];
    int          if_depth;
} pp64_ctx_t;

void pp64_init(pp64_ctx_t *ctx);
int  pp64_define(pp64_ctx_t *ctx, const char *name, const char *value);
int  pp64_undef(pp64_ctx_t *ctx, const char *name);
const char *pp64_lookup(const pp64_ctx_t *ctx, const char *name);
int  pp64_is_emitting(const pp64_ctx_t *ctx);
int  pp64_process_line(pp64_ctx_t *ctx, const char *line, char *out, int out_sz);

#endif
