#include "memprot/heap_safe64.h"
#include <stdlib.h>
#include <string.h>

void *heap_safe_alloc(size_t size, heap_safe_stats_t *st) {
    size_t total = sizeof(heap_safe_hdr_t) + HEAP_SAFE_REDZONE + size + HEAP_SAFE_REDZONE + sizeof(uint64_t);
    uint8_t *raw = (uint8_t *)malloc(total);
    if (!raw) return NULL;
    heap_safe_hdr_t *hdr = (heap_safe_hdr_t *)raw;
    hdr->magic = HEAP_SAFE_MAGIC_A;
    hdr->size = size;
    hdr->freed = 0;
    hdr->pad = 0;
    memset(raw + sizeof(heap_safe_hdr_t), 0xAB, HEAP_SAFE_REDZONE);
    void *user = raw + sizeof(heap_safe_hdr_t) + HEAP_SAFE_REDZONE;
    memset((uint8_t *)user + size, 0xCD, HEAP_SAFE_REDZONE);
    uint64_t foot = HEAP_SAFE_MAGIC_F;
    memcpy((uint8_t *)user + size + HEAP_SAFE_REDZONE, &foot, sizeof(foot));
    if (st) st->allocs++;
    return user;
}

int heap_safe_free(void *ptr, heap_safe_stats_t *st) {
    if (!ptr) return 0;
    uint8_t *raw = (uint8_t *)ptr - HEAP_SAFE_REDZONE - sizeof(heap_safe_hdr_t);
    heap_safe_hdr_t *hdr = (heap_safe_hdr_t *)raw;
    if (hdr->magic != HEAP_SAFE_MAGIC_A) {
        if (st) st->redzone_corrupts++;
        return -1;
    }
    if (hdr->freed) {
        if (st) st->double_frees++;
        return -2;
    }
    uint8_t *pre = raw + sizeof(heap_safe_hdr_t);
    uint8_t *post = (uint8_t *)ptr + hdr->size;
    for (size_t i = 0; i < HEAP_SAFE_REDZONE; i++) {
        if (pre[i] != 0xAB || post[i] != 0xCD) {
            if (st) st->redzone_corrupts++;
            return -3;
        }
    }
    uint64_t foot = 0;
    memcpy(&foot, post + HEAP_SAFE_REDZONE, sizeof(foot));
    if (foot != HEAP_SAFE_MAGIC_F) {
        if (st) st->redzone_corrupts++;
        return -4;
    }
    hdr->freed = 1;
    memset(ptr, 0xFE, hdr->size);
    if (st) st->frees++;
    free(raw);
    return 0;
}
