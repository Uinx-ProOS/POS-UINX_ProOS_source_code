#include "lib/slab64.h"

int slab64_init(slab64_t *s, void *pool_mem, uint8_t *bitmap, size_t obj_size, size_t capacity) {
    if (!s || !pool_mem || !bitmap || obj_size == 0 || capacity == 0) return -1;
    s->base = (uint8_t *)pool_mem;
    s->obj_size = obj_size;
    s->capacity = capacity;
    s->used = bitmap;
    s->in_use = 0;
    s->high_water = 0;
    for (size_t i = 0; i < capacity; i++) s->used[i] = 0;
    return 0;
}

void *slab64_alloc(slab64_t *s) {
    if (!s) return 0;
    for (size_t i = 0; i < s->capacity; i++) {
        if (!s->used[i]) {
            s->used[i] = 1;
            s->in_use++;
            if (s->in_use > s->high_water) s->high_water = s->in_use;
            uint8_t *ptr = s->base + i * s->obj_size;
            for (size_t k = 0; k < s->obj_size; k++) ptr[k] = 0;
            return ptr;
        }
    }
    return 0;
}

int slab64_free(slab64_t *s, void *ptr) {
    if (!s || !ptr) return -1;
    uint8_t *p = (uint8_t *)ptr;
    if (p < s->base) return -2;
    size_t diff = (size_t)(p - s->base);
    if ((diff % s->obj_size) != 0) return -3;
    size_t idx = diff / s->obj_size;
    if (idx >= s->capacity || !s->used[idx]) return -4;
    s->used[idx] = 0;
    s->in_use--;
    return 0;
}
