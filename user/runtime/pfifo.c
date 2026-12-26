#include "runtime/pfifo.h"

void pfifo_init(pfifo_t *f) { if (f) { f->head = f->tail = f->count = 0; } }

int pfifo_push(pfifo_t *f, uint64_t v) {
    if (!f || f->count >= PFIFO_CAP) return -1;
    f->items[f->tail] = v;
    f->tail = (f->tail + 1) % PFIFO_CAP;
    f->count++;
    return 0;
}

int pfifo_pop(pfifo_t *f, uint64_t *out) {
    if (!f || !out || f->count <= 0) return -1;
    *out = f->items[f->head];
    f->head = (f->head + 1) % PFIFO_CAP;
    f->count--;
    return 0;
}
