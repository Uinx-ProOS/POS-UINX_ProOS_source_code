#include "runtime/pspsc.h"

void pspsc_init(pspsc_t *q) { if (q) { q->head = 0; q->tail = 0; } }

int pspsc_push(pspsc_t *q, uint8_t b) {
    if (!q) return -1;
    uint32_t nxt = (q->head + 1u) % PSPSC_CAP;
    if (nxt == q->tail) return -1;
    q->buf[q->head] = b;
    q->head = nxt;
    return 0;
}

int pspsc_pop(pspsc_t *q, uint8_t *out) {
    if (!q || !out || q->tail == q->head) return -1;
    *out = q->buf[q->tail];
    q->tail = (q->tail + 1u) % PSPSC_CAP;
    return 0;
}
