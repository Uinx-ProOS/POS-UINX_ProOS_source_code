#include "tc/regalloc64.h"

int regalloc64_linear_scan(reg64_interval_t *vars, int count, int num_regs) {
    if (!vars || count < 0 || num_regs <= 0 || num_regs > 32) return -1;
    int end_at[32];
    for (int r = 0; r < num_regs; r++) end_at[r] = -1;
    int spills = 0;
    for (int i = 0; i < count; i++) {
        vars[i].reg = -1;
        vars[i].spill = -1;
        int picked = -1;
        for (int r = 0; r < num_regs; r++) {
            if (end_at[r] < vars[i].start) { picked = r; break; }
        }
        if (picked >= 0) {
            vars[i].reg = picked;
            end_at[picked] = vars[i].end;
        } else {
            vars[i].spill = spills++;
        }
    }
    return spills;
}
