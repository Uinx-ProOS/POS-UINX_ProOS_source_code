#include "fs/tar64.h"

uint64_t tar64_parse_octal(const char *s, size_t n) {
    uint64_t v = 0;
    for (size_t i = 0; i < n && s[i] != '\0'; i++) {
        if (s[i] == ' ') continue;
        if (s[i] < '0' || s[i] > '7') break;
        v = (v << 3) | (uint64_t)(s[i] - '0');
    }
    return v;
}

static int tar_streq(const char *a, const char *b) {
    while (*a && *b) {
        if (*a != *b) return 0;
        a++; b++;
    }
    return *a == *b;
}

int tar64_find(const uint8_t *archive, size_t archive_len, const char *path,
               const uint8_t **out_data, uint64_t *out_size) {
    if (!archive || !path) return -1;
    size_t off = 0;
    while (off + 512u <= archive_len) {
        const tar64_hdr_t *h = (const tar64_hdr_t *)(archive + off);
        if (h->name[0] == '\0') break;
        uint64_t sz = tar64_parse_octal(h->size, sizeof(h->size));
        off += 512u;
        if (off + sz > archive_len) return -2;
        if (tar_streq(h->name, path)) {
            if (out_data) *out_data = archive + off;
            if (out_size) *out_size = sz;
            return 0;
        }
        size_t aligned = (size_t)((sz + 511u) & ~511ULL);
        off += aligned;
    }
    return -3;
}
