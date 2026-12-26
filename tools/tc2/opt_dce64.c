#include "tc2/opt_dce64.h"

size_t dce64_eliminate(dce_inst_t *insts, size_t n) {
    if (!insts) return 0;
    size_t removed = 0;
    int reachable = 1;
    for (size_t i = 0; i < n; i++) {
        if (!reachable) {
            insts[i].alive = 0;
            removed++;
            continue;
        }
        insts[i].alive = 1;
        if (insts[i].op == 2 || insts[i].op == 3) reachable = 0;
    }
    return removed;
}
