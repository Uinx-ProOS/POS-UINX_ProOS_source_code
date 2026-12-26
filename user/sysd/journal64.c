#include "sysd/journal64.h"
#include <string.h>

static void cp_s(char *dst, size_t cap, const char *src) {
    if (!src) { dst[0] = '\0'; return; }
    size_t n = strlen(src);
    if (n >= cap) n = cap - 1u;
    memcpy(dst, src, n);
    dst[n] = '\0';
}

void jrn64_init(journal64_t *j) {
    if (!j) return;
    memset(j, 0, sizeof(*j));
}

void jrn64_append(journal64_t *j, uint64_t ts_ms, uint8_t prio, const char *unit, const char *msg) {
    if (!j) return;
    jrn64_ent_t *e = &j->ents[j->head];
    e->ts_ms = ts_ms;
    e->prio = prio;
    cp_s(e->unit, sizeof(e->unit), unit);
    cp_s(e->msg, sizeof(e->msg), msg);
    j->head = (j->head + 1u) % JRN64_CAP;
    if (j->count < JRN64_CAP) j->count++;
}

int jrn64_count_unit(const journal64_t *j, const char *unit) {
    if (!j || !unit) return 0;
    int c = 0;
    for (uint32_t i = 0; i < j->count; i++) {
        if (strcmp(j->ents[i].unit, unit) == 0) c++;
    }
    return c;
}
