#ifndef PROOS_SYSD_PKG64_H
#define PROOS_SYSD_PKG64_H

#include <stdint.h>

#define PKG64_MAX 32

typedef struct {
    int      installed;
    char     name[24];
    uint32_t major, minor, patch;
    int      dep_id; /* -1 if none */
} pkg64_t;

typedef struct {
    pkg64_t pkgs[PKG64_MAX];
    int     count;
} pkg64_db_t;

void pkg64_init(pkg64_db_t *db);
int  pkg64_add(pkg64_db_t *db, const char *name, uint32_t maj, uint32_t min, uint32_t pat, int dep_id);
int  pkg64_install(pkg64_db_t *db, int id);
int  pkg64_count_installed(const pkg64_db_t *db);

#endif
