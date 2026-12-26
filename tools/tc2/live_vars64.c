#include "tc2/live_vars64.h"

void live_vars64_compute(live_block64_t *b, uint64_t succ_in) {
    b->live_out = succ_in;
    b->live_in = b->use | (b->live_out & ~b->def);
}
