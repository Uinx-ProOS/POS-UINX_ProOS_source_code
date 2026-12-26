#ifndef PROOS_TC2_OPT_DCE64_H
#define PROOS_TC2_OPT_DCE64_H
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint8_t op;      /* 0=nop, 1=assign, 2=ret, 3=jmp */
    int     dst;
    int     src1;
    int     src2;
    uint8_t alive;
} dce_inst_t;
size_t dce64_eliminate(dce_inst_t *insts, size_t n);
#endif
