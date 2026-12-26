#include "posix/dirent64.h"
#include <string.h>

int dirent64_pack(pdirent64_t *dst, uint64_t ino, uint8_t type, const char *name) {
    if (!dst || !name) return -1;
    dst->d_ino = ino;
    dst->d_type = type;
    size_t n = strlen(name);
    if (n > 63) n = 63;
    memcpy(dst->d_name, name, n);
    dst->d_name[n] = '\0';
    return 0;
}
