#include "pcc.h"

void die(int line, const char *msg) {
    if (line > 0) fprintf(stderr, "pcc: line %d: %s\n", line, msg);
    else fprintf(stderr, "pcc: %s\n", msg);
    exit(1);
}

char *read_entire_file(const char *path) {
    FILE *fp = fopen(path, "rb");
    if (!fp) { perror(path); exit(1); }
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) die(0, "out of memory");
    size_t n = fread(buf, 1, (size_t)sz, fp);
    buf[n] = '\0';
    fclose(fp);
    return buf;
}
