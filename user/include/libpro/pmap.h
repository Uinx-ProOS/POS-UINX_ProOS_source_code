#ifndef PROOS_LIBPRO_PMAP_H
#define PROOS_LIBPRO_PMAP_H

#include <stdint.h>

#define PMAP64_CAP 64

typedef struct {
    uint8_t  state; /* 0=empty, 1=used, 2=tombstone */
    char     key[32];
    uint64_t val;
} pmap64_slot_t;

typedef struct {
    pmap64_slot_t slots[PMAP64_CAP];
    int           count;
} pmap64_t;

void pmap64_init(pmap64_t *m);
int  pmap64_set(pmap64_t *m, const char *key, uint64_t val);
int  pmap64_get(const pmap64_t *m, const char *key, uint64_t *out_val);
int  pmap64_del(pmap64_t *m, const char *key);

#endif
