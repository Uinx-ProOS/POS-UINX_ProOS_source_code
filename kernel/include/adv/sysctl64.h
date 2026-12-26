#ifndef PROOS_ADV_SYSCTL64_H
#define PROOS_ADV_SYSCTL64_H

#include <stdint.h>

#define SYSCTL64_MAX 32

typedef struct {
    int     used;
    int     readonly;
    char    key[40];
    int64_t val;
} sysctl64_ent_t;

typedef struct {
    sysctl64_ent_t ents[SYSCTL64_MAX];
} sysctl64_t;

void sysctl64_init(sysctl64_t *s);
int  sysctl64_define(sysctl64_t *s, const char *key, int64_t val, int readonly);
int  sysctl64_get(const sysctl64_t *s, const char *key, int64_t *out_val);
int  sysctl64_set(sysctl64_t *s, const char *key, int64_t val);

#endif
