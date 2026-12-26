#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pbin.h"

uint8_t *pbin_read_file(const char *path, uint32_t *out_size) {
    FILE *fp = fopen(path, "rb");
    if (!fp) { perror(path); return NULL; }
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0) { fclose(fp); return NULL; }
    uint8_t *buf = (uint8_t *)malloc(sz > 0 ? (size_t)sz : 1);
    if (!buf) { fclose(fp); return NULL; }
    size_t n = (sz > 0) ? fread(buf, 1, (size_t)sz, fp) : 0;
    fclose(fp);
    *out_size = (uint32_t)n;
    return buf;
}

int pbin_is_pelf(const uint8_t *buf, uint32_t size) {
    if (size < sizeof(PelfHeader)) return 0;
    PelfHeader hdr;
    memcpy(&hdr, buf, sizeof(hdr));
    return hdr.magic == PELF_MAGIC;
}

int pbin_is_pob(const uint8_t *buf, uint32_t size) {
    if (size < sizeof(PobHeader)) return 0;
    PobHeader hdr;
    memcpy(&hdr, buf, sizeof(hdr));
    return hdr.magic == POB_MAGIC;
}

const char *pelf_type_name(uint32_t t) {
    switch (t) {
        case PELF_TYPE_REL:    return "REL";
        case PELF_TYPE_EXEC:   return "EXEC";
        case PELF_TYPE_SHARED: return "SHARED";
        case PELF_TYPE_KERN:   return "KERN";
        default:               return "UNKNOWN";
    }
}

int pbin_write_file(const char *path, const uint8_t *buf, uint32_t size) {
    FILE *fp = fopen(path, "wb");
    if (!fp) { perror(path); return 0; }
    if (size > 0 && fwrite(buf, 1, size, fp) != size) {
        perror(path);
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}
