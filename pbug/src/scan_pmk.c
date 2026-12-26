#include <stdio.h>
#include <string.h>
#include "pbug.h"

void pbug_scan_pmk(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;
    g_stats.files_scanned++;

    char line[1024];
    int lineno = 0;
    while (fgets(line, sizeof(line), f)) {
        lineno++;
        g_stats.lines_scanned++;

        if ((strstr(line, "pautobuilder .") || strstr(line, "$(PAB) .")) && !strstr(line, "PAB_DIRECT=1"))
            pbug_report(SEV_ERROR, path, lineno, "pmk-loop", "pautobuilder recursion risk: prefix with PAB_DIRECT=1");
        if (strstr(line, "gcc ") && !strstr(line, "CC = gcc"))
            pbug_report(SEV_INFO, path, lineno, "gnu-dep", "direct gcc call found; consider $(CC)");
        if (strstr(line, "make ") && !strstr(line, "pmake") && !strstr(line, "PMAKE"))
            pbug_report(SEV_INFO, path, lineno, "gnu-make", "direct make call found; consider $(PMAKE)");
    }
    fclose(f);
}
