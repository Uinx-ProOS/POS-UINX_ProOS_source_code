#include "libpro/pheap.h"

void pheap64_init(pheap64_t *h) {
    if (h) h->len = 0;
}

int pheap64_push(pheap64_t *h, int32_t prio, uint32_t val) {
    if (!h || h->len >= PHEAP64_CAP) return -1;
    int i = h->len++;
    h->data[i].prio = prio;
    h->data[i].val = val;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p].prio <= h->data[i].prio) break;
        pheap64_item_t tmp = h->data[p];
        h->data[p] = h->data[i];
        h->data[i] = tmp;
        i = p;
    }
    return 0;
}

int pheap64_pop(pheap64_t *h, pheap64_item_t *out) {
    if (!h || h->len <= 0) return -1;
    if (out) *out = h->data[0];
    h->data[0] = h->data[--h->len];
    int i = 0;
    for (;;) {
        int l = 2 * i + 1, r = 2 * i + 2, best = i;
        if (l < h->len && h->data[l].prio < h->data[best].prio) best = l;
        if (r < h->len && h->data[r].prio < h->data[best].prio) best = r;
        if (best == i) break;
        pheap64_item_t tmp = h->data[i];
        h->data[i] = h->data[best];
        h->data[best] = tmp;
        i = best;
    }
    return 0;
}
