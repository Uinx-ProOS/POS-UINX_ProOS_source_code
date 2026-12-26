#ifndef PROOS_FS2_BLOOM64_H
#define PROOS_FS2_BLOOM64_H

#include <stdint.h>

#define BLOOM64_BITS 1024u

typedef struct {
    uint8_t bits[BLOOM64_BITS / 8u];
    uint32_t inserts;
} bloom64_t;

void bloom64_init(bloom64_t *b);
void bloom64_add(bloom64_t *b, const void *data, uint32_t len);
int  bloom64_might_contain(const bloom64_t *b, const void *data, uint32_t len);

#endif
