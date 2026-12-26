#include "tc/cfg64.h"
#include <string.h>

void cfg64_init(cfg64_t *g) {
    if (!g) return;
    memset(g, 0, sizeof(*g));
}

int cfg64_new_block(cfg64_t *g) {
    if (!g || g->nblocks >= CFG64_MAX_BLOCKS) return -1;
    return g->nblocks++;
}

int cfg64_add_edge(cfg64_t *g, int from, int to) {
    if (!g || from < 0 || to < 0 || from >= g->nblocks || to >= g->nblocks) return -1;
    g->blocks[from].succ_mask |= (1u << to);
    g->blocks[to].pred_mask |= (1u << from);
    return 0;
}

uint32_t cfg64_reachable(const cfg64_t *g, int entry) {
    if (!g || entry < 0 || entry >= g->nblocks) return 0;
    uint32_t visited = (1u << entry);
    uint32_t work = visited;
    while (work) {
        int b = 0;
        while (!(work & (1u << b))) b++;
        work &= ~(1u << b);
        uint32_t nxt = g->blocks[b].succ_mask & ~visited;
        visited |= nxt;
        work |= nxt;
    }
    return visited;
}
