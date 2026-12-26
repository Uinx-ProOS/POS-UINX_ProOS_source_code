#ifndef PCC_CODEGEN_H
#define PCC_CODEGEN_H

#include <stdio.h>
#include "ast.h"

void codegen_set_compile_only(int compile_only);
void codegen_program(Func *funcs, FILE *out, int bits, int is_shared);
void codegen_program_mode(Func *funcs, FILE *out, const char *mode, int is_shared);

#endif
