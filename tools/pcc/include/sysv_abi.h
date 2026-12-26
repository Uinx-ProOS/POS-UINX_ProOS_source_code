#ifndef PCC_SYSV_ABI_H
#define PCC_SYSV_ABI_H
#include <stdio.h>

#define PCC_MAX_GLOBALS 128

typedef struct {
    char name[64];
    long init_val;
    int  size;
    int  is_static;
    int  has_init;
} GlobalVar;

const char *sysv_arg_reg(int index);
int  sysv_max_reg_args(void);
void global_registry_reset(void);
int  global_add(const char *name, long init_val, int size, int is_static, int has_init);
int  global_exists(const char *name);
void global_emit_data_section(FILE *out, int bits);
void sysv_emit_prologue_saves(FILE *out, int param_count);
void sysv_emit_call(FILE *out, const char *fn_name, int arg_count);

#endif
