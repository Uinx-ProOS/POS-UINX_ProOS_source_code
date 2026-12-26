#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "pab.h"

int pab_has_ext(const char *n, const char *e) {
    size_t nl = strlen(n), el = strlen(e);
    return nl > el && strcmp(n + nl - el, e) == 0;
}

int pab_exists(const char *p) {
    struct stat st; return stat(p, &st) == 0;
}

int pab_run_cmd(const char *cmd, int dry) {
    printf("pautobuilder: %s\n", cmd);
    return dry ? 0 : (system(cmd) == 0 ? 0 : 1);
}
