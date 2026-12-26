#include "tc/peephole64.h"

int peephole64_optimize(ph_insn_t *insns, int count) {
    if (!insns || count <= 0) return 0;
    int changed = 0;
    for (int i = 0; i < count; i++) {
        if (insns[i].op == PH_MOV_REG && insns[i].dst == insns[i].src) {
            insns[i].op = PH_NOP;
            changed++;
        } else if (insns[i].op == PH_ADD_IMM && insns[i].imm == 0) {
            insns[i].op = PH_NOP;
            changed++;
        } else if (insns[i].op == PH_MUL_IMM && insns[i].imm == 1) {
            insns[i].op = PH_NOP;
            changed++;
        } else if (insns[i].op == PH_MUL_IMM && insns[i].imm == 0) {
            insns[i].op = PH_MOV_IMM;
            insns[i].imm = 0;
            changed++;
        }
    }
    return changed;
}
