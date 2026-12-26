#include "net3/qos_tbf.h"

void qos_tbf_init(qos_tbf_t *t, uint64_t rate_per_sec, uint64_t burst_bytes, uint64_t now_ms) {
    if (!t) return;
    t->rate_per_sec = rate_per_sec;
    t->capacity = burst_bytes;
    t->tokens = burst_bytes;
    t->last_ms = now_ms;
    t->dropped = 0;
}

int qos_tbf_consume(qos_tbf_t *t, uint64_t bytes, uint64_t now_ms) {
    if (!t) return -1;
    if (now_ms > t->last_ms) {
        uint64_t dt = now_ms - t->last_ms;
        uint64_t add = (t->rate_per_sec * dt) / 1000ULL;
        t->tokens += add;
        if (t->tokens > t->capacity) t->tokens = t->capacity;
        t->last_ms = now_ms;
    }
    if (t->tokens >= bytes) {
        t->tokens -= bytes;
        return 0;
    }
    t->dropped++;
    return -1;
}
