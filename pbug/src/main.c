#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include "pbug.h"

void pbug_scan_dir(const char *dir) {
    struct stat st;
    if (stat(dir, &st) != 0) {
        fprintf(stderr, "pbug: cannot access '%s'\n", dir);
        return;
    }
    if (!S_ISDIR(st.st_mode)) {
        if (pbug_has_ext(dir, ".c") || pbug_has_ext(dir, ".h")) pbug_scan_c(dir);
        else if (pbug_has_ext(dir, ".pmk")) pbug_scan_pmk(dir);
        return;
    }
    DIR *d = opendir(dir);
    if (!d) return;
    struct dirent *de;
    char path[1024];
    while ((de = readdir(d))) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        if (strcmp(de->d_name, "build") == 0 || strcmp(de->d_name, ".git") == 0) continue;
        snprintf(path, sizeof(path), "%s/%s", dir, de->d_name);
        if (stat(path, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) pbug_scan_dir(path);
        else if (pbug_has_ext(de->d_name, ".c") || pbug_has_ext(de->d_name, ".h")) pbug_scan_c(path);
        else if (pbug_has_ext(de->d_name, ".pmk")) pbug_scan_pmk(path);
    }
    closedir(d);
}

int main(int argc, char **argv) {
    const char *target = (argc > 1) ? argv[1] : ".";
    if (strcmp(target, "--version") == 0 || strcmp(target, "-V") == 0) {
        printf("pbug %s (ProOS Static Bug Scanner)\n", PBUG_VERSION);
        return 0;
    }
    printf("pbug %s scanning '%s'...\n", PBUG_VERSION, target);
    pbug_scan_dir(target);
    printf("\nSummary: %d file(s), %d line(s) | %d error(s), %d warning(s)\n",
           g_stats.files_scanned, g_stats.lines_scanned, g_stats.errors, g_stats.warnings);
    return g_stats.errors > 0 ? 1 : 0;
}
