#ifndef PROOS_POSIX_DIRENT64_H
#define PROOS_POSIX_DIRENT64_H
#include <stdint.h>
#include <stddef.h>
typedef struct {
    uint64_t d_ino;
    uint8_t  d_type;
    char     d_name[64];
} pdirent64_t;
int dirent64_pack(pdirent64_t *dst, uint64_t ino, uint8_t type, const char *name);
#endif
