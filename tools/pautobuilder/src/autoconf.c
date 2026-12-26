#include <stdio.h>
#include <sys/stat.h>
#include "pab.h"

int pab_autoconf(const char *dir, const char *target) {
    char p[512]; snprintf(p, sizeof(p), "%s/configure", dir);
    FILE *f = fopen(p, "w"); if (!f) return 1;
    fprintf(f, "#!/usr/bin/env sh\nTARGET=\"%s\"\nfor a in \"$@\"; do\n  case \"$a\" in\n    --target=*) TARGET=\"${a#--target=}\" ;;\n  esac\ndone\nexec pautobuilder configure \"%s\" --target=\"$TARGET\"\n", target, dir);
    fclose(f); chmod(p, 0755);
    printf("autoconf: generated executable %s\n", p);
    return 0;
}
