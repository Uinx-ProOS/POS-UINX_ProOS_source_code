#ifndef PROOS_TC_REGALLOC64_H
#define PROOS_TC_REGALLOC64_H

#include <stdint.h>

#define REG64_NUM_PHYS 6
#define REG64_MAX_VARS 32

typedef struct {
    int start;
    int end;
    int reg;   /* -1 if spilled */
    int spill; /* stack slot index or -1 */
} reg64_interval_t;

int regalloc64_linear_scan(reg64_interval_t *vars, int count, int num_regs);

#endif
