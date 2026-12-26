#include "mm2/buddy64.h"
#include <string.h>

static void list_push(buddy64_t *b, int ord, int idx) {
    int h = b->free_head[ord];
    b->prev[idx] = -1;
    b->next[idx] = h;
    if (h >= 0) b->prev[h] = idx;
    b->free_head[ord] = idx;
    b->order[idx] = (int8_t)ord;
    b->used[idx] = 0;
}

static void list_remove(buddy64_t *b, int ord, int idx) {
    int p = b->prev[idx], n = b->next[idx];
    if (p >= 0) b->next[p] = n;
    else b->free_head[ord] = n;
    if (n >= 0) b->prev[n] = p;
    b->next[idx] = -1;
    b->prev[idx] = -1;
}

void buddy64_init(buddy64_t *b, size_t num_pages) {
    memset(b, 0, sizeof(*b));
    if (num_pages > BUDDY64_MAX_PAGES) num_pages = BUDDY64_MAX_PAGES;
    b->total_pages = num_pages;
    for (int i = 0; i <= BUDDY64_MAX_ORDER; i++) b->free_head[i] = -1;
    for (size_t i = 0; i < BUDDY64_MAX_PAGES; i++) {
        b->next[i] = -1; b->prev[i] = -1; b->order[i] = -1; b->used[i] = 1;
    }
    size_t idx = 0;
    while (idx < num_pages) {
        int ord = 0;
        while (ord < BUDDY64_MAX_ORDER) {
            size_t span = (size_t)1U << (ord + 1);
            if ((idx & (span - 1)) != 0 || idx + span > num_pages) break;
            ord++;
        }
        list_push(b, ord, (int)idx);
        size_t span = (size_t)1U << ord;
        b->free_pages += span;
        idx += span;
    }
}

int buddy64_alloc(buddy64_t *b, int order) {
    if (!b || order < 0 || order > BUDDY64_MAX_ORDER) return -1;
    int cur = order;
    while (cur <= BUDDY64_MAX_ORDER && b->free_head[cur] < 0) cur++;
    if (cur > BUDDY64_MAX_ORDER) return -1;
    int idx = b->free_head[cur];
    list_remove(b, cur, idx);
    while (cur > order) {
        cur--;
        int buddy = idx + (1 << cur);
        list_push(b, cur, buddy);
        b->splits++;
    }
    b->used[idx] = 1;
    b->order[idx] = (int8_t)order;
    b->free_pages -= ((size_t)1U << order);
    b->alloc_ops++;
    return idx;
}

int buddy64_free(buddy64_t *b, int page_idx, int order) {
    if (!b || page_idx < 0 || (size_t)page_idx >= b->total_pages) return -1;
    if (order < 0 || order > BUDDY64_MAX_ORDER || !b->used[page_idx]) return -1;
    size_t freed = (size_t)1U << order;
    int idx = page_idx;
    while (order < BUDDY64_MAX_ORDER) {
        int buddy = idx ^ (1 << order);
        if (buddy < 0 || (size_t)buddy >= b->total_pages) break;
        if (b->used[buddy] || b->order[buddy] != order) break;
        list_remove(b, order, buddy);
        if (buddy < idx) idx = buddy;
        order++;
        b->merges++;
    }
    list_push(b, order, idx);
    b->free_pages += freed;
    b->free_ops++;
    return 0;
}

size_t buddy64_free_count(const buddy64_t *b) {
    return b ? b->free_pages : 0;
}
