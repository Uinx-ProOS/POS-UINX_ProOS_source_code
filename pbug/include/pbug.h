#ifndef PBUG_H
#define PBUG_H

#define PBUG_VERSION "0.1.0"

typedef enum {
    SEV_INFO = 0,
    SEV_WARN,
    SEV_ERROR
} BugSev;

typedef struct {
    int errors;
    int warnings;
    int files_scanned;
    int lines_scanned;
} BugStats;

extern BugStats g_stats;

int pbug_has_ext(const char *name, const char *ext);
void pbug_report(BugSev sev, const char *path, int line, const char *rule, const char *msg);
void pbug_scan_c(const char *path);
void pbug_scan_pmk(const char *path);
void pbug_scan_dir(const char *dir);

#endif
