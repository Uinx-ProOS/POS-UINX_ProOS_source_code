#ifndef PROOS_TAR64_H
#define PROOS_TAR64_H

#include <stdint.h>
#include <stddef.h>

typedef struct __attribute__((packed)) {
    char name[100];
    char mode[8];
    char uid[8];
    char gid[8];
    char size[12];
    char mtime[12];
    char chksum[8];
    char typeflag;
    char linkname[100];
    char magic[6];
    char version[2];
    char uname[32];
    char gname[32];
    char devmajor[8];
    char devminor[8];
    char prefix[155];
    char pad[12];
} tar64_hdr_t;

uint64_t tar64_parse_octal(const char *s, size_t n);
int      tar64_find(const uint8_t *archive, size_t archive_len, const char *path,
                    const uint8_t **out_data, uint64_t *out_size);

#endif
