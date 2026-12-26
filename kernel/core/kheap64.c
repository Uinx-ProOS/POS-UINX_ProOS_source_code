#include "core/kheap64.h"

static size_t align16(size_t n) {
    return (n + 15u) & ~(size_t)15u;
}

int kheap64_init(kheap64_t *h, void *buf, size_t size) {
    size_t hdr = align16(sizeof(kheap_blk_t));
    if (!h || !buf || size < hdr + 32u) return -1;
    h->base = (uint8_t *)buf;
    h->total = size;
    h->used_bytes = 0;
    h->allocs = 0;
    h->frees = 0;
    h->head = (kheap_blk_t *)buf;
    h->head->magic = KHEAP64_MAGIC;
    h->head->is_free = 1;
    h->head->size = size - hdr;
    h->head->next = NULL;
    h->head->prev = NULL;
    return 0;
}

void *kheap64_alloc(kheap64_t *h, size_t size) {
    if (!h || size == 0) return NULL;
    size_t need = align16(size);
    size_t hdr = align16(sizeof(kheap_blk_t));
    for (kheap_blk_t *b = h->head; b; b = b->next) {
        if (b->magic != KHEAP64_MAGIC) return NULL;
        if (!b->is_free || b->size < need) continue;
        if (b->size >= need + hdr + 16u) {
            kheap_blk_t *sp = (kheap_blk_t *)((uint8_t *)b + hdr + need);
            sp->magic = KHEAP64_MAGIC;
            sp->is_free = 1;
            sp->size = b->size - need - hdr;
            sp->next = b->next;
            sp->prev = b;
            if (b->next) b->next->prev = sp;
            b->next = sp;
            b->size = need;
        }
        b->is_free = 0;
        h->used_bytes += b->size;
        h->allocs++;
        return (uint8_t *)b + hdr;
    }
    return NULL;
}

int kheap64_free(kheap64_t *h, void *ptr) {
    if (!h || !ptr) return -1;
    size_t hdr = align16(sizeof(kheap_blk_t));
    kheap_blk_t *b = (kheap_blk_t *)((uint8_t *)ptr - hdr);
    if (b->magic != KHEAP64_MAGIC || b->is_free) return -1;
    b->is_free = 1;
    h->used_bytes -= b->size;
    h->frees++;
    if (b->next && b->next->is_free) {
        kheap_blk_t *n = b->next;
        b->size += hdr + n->size;
        b->next = n->next;
        if (n->next) n->next->prev = b;
    }
    if (b->prev && b->prev->is_free) {
        kheap_blk_t *p = b->prev;
        p->size += hdr + b->size;
        p->next = b->next;
        if (b->next) b->next->prev = p;
    }
    return 0;
}

int kheap64_check(const kheap64_t *h) {
    if (!h || !h->head) return -1;
    for (const kheap_blk_t *b = h->head; b; b = b->next) {
        if (b->magic != KHEAP64_MAGIC) return -1;
    }
    return 0;
}
