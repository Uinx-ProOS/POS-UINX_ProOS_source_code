#include "ssa64.h"
#include <string.h>

static const char *PHYS_NAMES[SSA_PHYS_REGS] = {
    "rbx", "r12", "r13", "r14", "r15", "r8", "r9", "r10", "r11", "rcx"
};

const char *ssa64_phys_reg_name(int reg_id) {
    if (reg_id < 0 || reg_id >= SSA_PHYS_REGS) return "stack";
    return PHYS_NAMES[reg_id];
}

int ssa64_peephole(ir_module_t *m) {
    if (!m) return 0;
    int changes = 0;
    for (int i = 0; i < m->ninstr; i++) {
        ir_instr_t *ins = &m->instrs[i];
        if (ins->op == IR_MOV && ins->dst == ins->a) {
            ins->op = IR_NOP;
            changes++;
        } else if (ins->op == IR_ADD && ins->b == 0 && ins->imm == 0) {
            ins->op = IR_MOV;
            changes++;
        } else if (ins->op == IR_SUB && ins->b == 0 && ins->imm == 0) {
            ins->op = IR_MOV;
            changes++;
        }
    }
    return changes;
}

int ssa64_alloc_registers(const ir_module_t *m, int *out_reg_map, int max_vregs) {
    if (!m || !out_reg_map || max_vregs <= 0) return -1;
    int first_use[256];
    int last_use[256];
    int limit = (m->next_vreg < max_vregs && m->next_vreg < 256) ? m->next_vreg : (max_vregs < 256 ? max_vregs : 256);

    for (int v = 0; v < limit; v++) {
        first_use[v] = -1;
        last_use[v] = -1;
        out_reg_map[v] = -1;
    }

    for (int i = 0; i < m->ninstr; i++) {
        const ir_instr_t *ins = &m->instrs[i];
        int vs[3] = {ins->dst, ins->a, ins->b};
        for (int k = 0; k < 3; k++) {
            int v = vs[k];
            if (v > 0 && v < limit) {
                if (first_use[v] < 0) first_use[v] = i;
                last_use[v] = i;
            }
        }
    }

    int reg_end[SSA_PHYS_REGS];
    for (int r = 0; r < SSA_PHYS_REGS; r++) reg_end[r] = -1;

    int assigned = 0;
    for (int v = 1; v < limit; v++) {
        if (first_use[v] < 0) continue;
        for (int r = 0; r < SSA_PHYS_REGS; r++) {
            if (reg_end[r] < first_use[v]) {
                out_reg_map[v] = r;
                reg_end[r] = last_use[v];
                assigned++;
                break;
            }
        }
    }
    return assigned;
}
