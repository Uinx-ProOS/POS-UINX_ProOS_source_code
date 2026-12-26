#include <stdio.h>
#include <string.h>
#include "pbug.h"

BugStats g_stats = {0, 0, 0, 0};

int pbug_has_ext(const char *name, const char *ext) {
    size_t nl = strlen(name), el = strlen(ext);
    return nl > el && strcmp(name + nl - el, ext) == 0;
}

void pbug_report(BugSev sev, const char *path, int line, const char *rule, const char *msg) {
    const char *tag = (sev == SEV_ERROR) ? "\033[1;31mERROR\033[0m" :
                      (sev == SEV_WARN)  ? "\033[1;33mWARN\033[0m"  : "\033[1;36mINFO\033[0m";
    if (sev == SEV_ERROR) g_stats.errors++;
    else if (sev == SEV_WARN) g_stats.warnings++;

    if (line > 0)
        printf("[%s] %s:%d [%s] %s\n", tag, path, line, rule, msg);
    else
        printf("[%s] %s [%s] %s\n", tag, path, rule, msg);
}
