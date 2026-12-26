#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include "prinit.h"

static char log_path[256] = DEFAULT_LOG;

void pr_log_init(const char *path) {
    if (path && *path) snprintf(log_path, sizeof(log_path), "%s", path);
}

void pr_log(const char *level, const char *fmt, ...) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char ts[32] = "00:00:00";
    if (tm) strftime(ts, sizeof(ts), "%Y-%m-%d %H:%M:%S", tm);

    char msg[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);

    printf("[%s] [prinit/%s] %s\n", ts, level, msg);
    fflush(stdout);

    FILE *f = fopen(log_path, "a");
    if (f) {
        fprintf(f, "[%s] [prinit/%s] %s\n", ts, level, msg);
        fclose(f);
    }
}

void pr_log_tail(const char *path, int lines) {
    if (!path || !*path) path = log_path;
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "prinit: no log file at '%s'\n", path); return; }
    char *buf[256];
    int count = 0;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char *dup = strdup(line);
        if (!dup) break;
        if (count < 256) buf[count++] = dup;
        else { free(buf[0]); memmove(buf, buf + 1, 255 * sizeof(char *)); buf[255] = dup; }
    }
    fclose(f);
    int start = (count > lines) ? (count - lines) : 0;
    for (int i = start; i < count; i++) fputs(buf[i], stdout);
    for (int i = 0; i < count; i++) free(buf[i]);
}
