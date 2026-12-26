#include "adv/audit64.h"
#include <string.h>

void audit64_init(audit64_t *a) {
    if (!a) return;
    memset(a, 0, sizeof(*a));
    a->enabled = 1;
}

void audit64_log(audit64_t *a, uint64_t ts_ms, uint32_t pid, uint32_t uid, uint32_t event_id, int32_t result) {
    if (!a || !a->enabled) return;
    audit64_rec_t *r = &a->recs[a->head];
    r->ts_ms = ts_ms;
    r->pid = pid;
    r->uid = uid;
    r->event_id = event_id;
    r->result = result;
    a->head = (a->head + 1u) % AUDIT64_CAP;
    if (a->count < AUDIT64_CAP) a->count++;
}

int audit64_count_failures(const audit64_t *a) {
    if (!a) return 0;
    int f = 0;
    for (uint32_t i = 0; i < a->count; i++) {
        if (a->recs[i].result < 0) f++;
    }
    return f;
}
