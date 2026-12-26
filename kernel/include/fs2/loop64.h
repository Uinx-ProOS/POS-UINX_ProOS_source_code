#ifndef PROOS_FS2_LOOP64_H
#define PROOS_FS2_LOOP64_H

#include <stdint.h>

#define LOOP64_MAX 8

typedef struct {
    int      attached;
    int      readonly;
    uint64_t offset;
    uint64_t size;
    char     backing[48];
} loop64_dev_t;

typedef struct {
    loop64_dev_t devs[LOOP64_MAX];
} loop64_mgr_t;

void loop64_init(loop64_mgr_t *m);
int  loop64_attach(loop64_mgr_t *m, const char *path, uint64_t offset, uint64_t size, int ro);
int  loop64_detach(loop64_mgr_t *m, int id);

#endif
