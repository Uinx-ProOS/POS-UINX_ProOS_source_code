#ifndef PROOS_SSA64_H
#define PROOS_SSA64_H

#include "ir64.h"

#define SSA_PHYS_REGS 10

int ssa64_peephole(ir_module_t *m);
int ssa64_alloc_registers(const ir_module_t *m, int *out_reg_map, int max_vregs);
const char *ssa64_phys_reg_name(int reg_id);

#endif
