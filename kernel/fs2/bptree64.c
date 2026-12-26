#include "fs2/bptree64.h"
#include <string.h>

void bpt64_init(bpt64_index_t *t) {
    if (!t) return;
    t->len = 0;
}

static int lower_bound(const bpt64_index_t *t, uint64_t key) {
    int lo = 0, hi = t->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (t->items[mid].key < key) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int bpt64_put(bpt64_index_t *t, uint64_t key, uint64_t val) {
    if (!t) return -1;
    int pos = lower_bound(t, key);
    if (pos < t->len && t->items[pos].key == key) {
        t->items[pos].val = val;
        return 0;
    }
    if (t->len >= BPT64_CAP) return -1;
    for (int i = t->len; i > pos; i--) t->items[i] = t->items[i - 1];
    t->items[pos].key = key;
    t->items[pos].val = val;
    t->len++;
    return 0;
}

int bpt64_get(const bpt64_index_t *t, uint64_t key, uint64_t *out_val) {
    if (!t) return -1;
    int pos = lower_bound(t, key);
    if (pos < t->len && t->items[pos].key == key) {
        if (out_val) *out_val = t->items[pos].val;
        return 0;
    }
    return -1;
}
