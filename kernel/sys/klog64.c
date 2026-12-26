#include "sys/klog64.h"
#include <string.h>

void klog64_init(klog64_t *l, uint8_t min_level) {
    if (!l) return;
    memset(l, 0, sizeof(*l));
    l->min_level = min_level;
}

void klog64_write(klog64_t *l, uint64_t ts_ms, uint8_t level, const char *msg) {
    if (!l || !msg || level > l->min_level) return;
    klog64_rec_t *r = &l->recs[l->head];
    r->ts_ms = ts_ms;
    r->level = level;
    size_t n = strlen(msg);
    if (n >= KLOG64_MAX_MSG) n = KLOG64_MAX_MSG - 1u;
    memcpy(r->msg, msg, n);
    r->msg[n] = '\0';
    l->head = (l->head + 1u) % KLOG64_LINES;
    if (l->count < KLOG64_LINES) l->count++;
}

int klog64_read_idx(const klog64_t *l, uint32_t idx, klog64_rec_t *out) {
    if (!l || !out || idx >= l->count) return -1;
    uint32_t start = (l->count < KLOG64_LINES) ? 0u : l->head;
    uint32_t pos = (start + idx) % KLOG64_LINES;
    *out = l->recs[pos];
    return 0;
}

uint32_t klog64_filter_count(const klog64_t *l, uint8_t max_level) {
    if (!l) return 0;
    uint32_t c = 0;
    klog64_rec_t r;
    for (uint32_t i = 0; i < l->count; i++) {
        if (klog64_read_idx(l, i, &r) == 0 && r.level <= max_level) c++;
    }
    return c;
}
