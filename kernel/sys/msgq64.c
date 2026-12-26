#include "sys/msgq64.h"
#include <string.h>

void msgq64_init(msgq64_t *q) {
    if (!q) return;
    memset(q, 0, sizeof(*q));
}

int msgq64_send(msgq64_t *q, uint32_t type, uint32_t prio, const void *data, uint16_t len) {
    if (!q || len > MSGQ64_MAX_DATA || q->count >= MSGQ64_CAP) return -1;
    for (int i = 0; i < MSGQ64_CAP; i++) {
        if (!q->items[i].used) {
            q->items[i].used = 1;
            q->items[i].type = type;
            q->items[i].prio = prio;
            q->items[i].len = len;
            if (data && len) memcpy(q->items[i].data, data, len);
            q->count++;
            q->sent++;
            return 0;
        }
    }
    return -1;
}

int msgq64_recv(msgq64_t *q, uint32_t *out_type, void *dst, uint16_t max_len) {
    if (!q || q->count == 0) return -1;
    int best = -1;
    for (int i = 0; i < MSGQ64_CAP; i++) {
        if (!q->items[i].used) continue;
        if (best < 0 || q->items[i].prio > q->items[best].prio) best = i;
    }
    if (best < 0) return -1;
    msgq64_item_t *it = &q->items[best];
    uint16_t n = it->len < max_len ? it->len : max_len;
    if (out_type) *out_type = it->type;
    if (dst && n) memcpy(dst, it->data, n);
    it->used = 0;
    q->count--;
    q->recvd++;
    return (int)n;
}
