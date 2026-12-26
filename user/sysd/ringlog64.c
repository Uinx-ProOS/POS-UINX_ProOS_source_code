#include "sysd/ringlog64.h"
#include <string.h>

void ringlog64_init(ringlog64_t *r) {
    if (!r) return;
    memset(r, 0, sizeof(*r));
}

void ringlog64_write(ringlog64_t *r, const uint8_t *data, size_t n) {
    if (!r || !data) return;
    for (size_t i = 0; i < n; i++) {
        r->buf[r->head] = data[i];
        r->head = (r->head + 1u) % RLOG64_CAP;
        if (r->len < RLOG64_CAP) r->len++;
        else r->tail = (r->tail + 1u) % RLOG64_CAP;
    }
}

int ringlog64_read(ringlog64_t *r, uint8_t *dst, size_t max_n) {
    if (!r || !dst) return 0;
    size_t out = 0;
    while (out < max_n && r->len > 0) {
        dst[out++] = r->buf[r->tail];
        r->tail = (r->tail + 1u) % RLOG64_CAP;
        r->len--;
    }
    return (int)out;
}
