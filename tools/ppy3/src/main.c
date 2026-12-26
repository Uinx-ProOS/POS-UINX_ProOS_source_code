#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ppy3.h"

static char *read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "ppy3: cannot open '%s'\n", path); exit(1); }
    fseek(f, 0, SEEK_END); long sz = ftell(f); fseek(f, 0, SEEK_SET);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) { fprintf(stderr, "ppy3: out of memory\n"); exit(1); }
    size_t n = fread(buf, 1, (size_t)sz, f);
    buf[n] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char **argv) {
    if (argc == 1) { ppy3_repl(); return 0; }
    if (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-V") == 0) {
        printf("ppy3 %s (ProOS standalone Python runner)\n", PPY3_VERSION);
        return 0;
    }
    if (strcmp(argv[1], "-c") == 0 && argc >= 3) {
        return ppy3_run_source(argv[2], "<string>");
    }
    char *src = read_file(argv[1]);
    int rc = ppy3_run_source(src, argv[1]);
    free(src);
    return rc;
}
