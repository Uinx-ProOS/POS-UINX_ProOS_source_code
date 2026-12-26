#ifndef PROOS_SLAB64_H
#define PROOS_SLAB64_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t *base;
    size_t   obj_size;
    size_t   capacity;
    uint8_t *used;
    size_t   in_use;
    size_t   high_water;
} slab64_t;

int   slab64_init(slab64_t *s, void *pool_mem, uint8_t *bitmap, size_t obj_size, size_t capacity);
void *slab64_alloc(slab64_t *s);
int   slab64_free(slab64_t *s, void *ptr);

#endif
