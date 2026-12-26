#ifndef PROOS_SYSD_JOURNAL64_H
#define PROOS_SYSD_JOURNAL64_H

#include <stdint.h>

#define JRN64_CAP 32

typedef struct {
    uint64_t ts_ms;
    uint8_t  prio;
    char     unit[20];
    char     msg[64];
} jrn64_ent_t;

typedef struct {
    jrn64_ent_t ents[JRN64_CAP];
    uint32_t    head;
    uint32_t    count;
} journal64_t;

void jrn64_init(journal64_t *j);
void jrn64_append(journal64_t *j, uint64_t ts_ms, uint8_t prio, const char *unit, const char *msg);
int  jrn64_count_unit(const journal64_t *j, const char *unit);

#endif
