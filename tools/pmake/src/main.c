#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "pmake.h"

#define PMAKE_VERSION "0.5.0-x64-gnu"

static void pmake_help(void) {
    puts("Usage: pmake [options] [target] ...");
    puts("Options:");
    puts("  -f FILE, --file=FILE, --makefile=FILE  Read FILE as a makefile.");
    puts("  -C DIR, --directory=DIR                Change to DIR before doing anything.");
    puts("  -j [N], --jobs[=N]                     Allow N jobs at once.");
    puts("  -n, --just-print, --dry-run            Don't actually run any recipe.");
    puts("  -B, --always-make                      Unconditionally make all targets.");
    puts("  -s, --silent, --quiet                  Don't echo recipes.");
    puts("  -k, --keep-going                       Keep going when some targets can't be made.");
    puts("  --no-print-directory                   Don't print directory enter/leave.");
    puts("  -v, --version                          Print the version number and exit.");
    puts("  -h, --help                             Print this message and exit.");
}

int main(int argc, char **argv) {
    const char *file = "ProOS.pmk", *dir = NULL, *target = NULL;
    const char *ovr_k[32], *ovr_v[32];
    int novr = 0;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "-f") == 0 && i + 1 < argc) file = argv[++i];
        else if (strncmp(a, "--file=", 7) == 0) file = a + 7;
        else if (strncmp(a, "--makefile=", 11) == 0) file = a + 11;
        else if (strcmp(a, "-C") == 0 && i + 1 < argc) dir = argv[++i];
        else if (strncmp(a, "--directory=", 12) == 0) dir = a + 12;
        else if (strcmp(a, "-j") == 0 && i + 1 < argc && argv[i+1][0] != '-') { i++; continue; }
        else if (strncmp(a, "-j", 2) == 0 || strncmp(a, "--jobs", 6) == 0) continue;
        else if (strcmp(a, "-n") == 0 || strcmp(a, "--just-print") == 0 || strcmp(a, "--dry-run") == 0) opt_dry = 1;
        else if (strcmp(a, "-B") == 0 || strcmp(a, "--always-make") == 0) opt_force = 1;
        else if (strcmp(a, "-s") == 0 || strcmp(a, "--silent") == 0 || strcmp(a, "--quiet") == 0) opt_silent = 1;
        else if (strcmp(a, "-k") == 0 || strcmp(a, "--keep-going") == 0) opt_keep = 1;
        else if (strcmp(a, "--no-print-directory") == 0) continue;
        else if (strcmp(a, "--version") == 0 || strcmp(a, "-v") == 0) {
            puts("GNU Make compatible pmake (ProOS Toolchain) " PMAKE_VERSION);
            return 0;
        } else if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            pmake_help();
            return 0;
        } else {
            const char *eq = strchr(a, '=');
            if (eq && eq != a && novr < 32) {
                size_t kl = (size_t)(eq - a);
                char *k = (char *)malloc(kl + 1);
                if (!k) { fprintf(stderr, "pmake: out of memory\n"); return 1; }
                memcpy(k, a, kl); k[kl] = '\0';
                ovr_k[novr] = k;
                ovr_v[novr] = eq + 1;
                novr++;
            } else if (!target) {
                target = a;
            }
        }
    }

    if (dir && chdir(dir) != 0) { fprintf(stderr, "pmake: *** %s: No such file or directory.  Stop.\n", dir); return 2; }
    if (access(file, R_OK) != 0 && strcmp(file, "ProOS.pmk") == 0 && access("Makefile", R_OK) == 0)
        file = "Makefile";
    if (pm_parse_file(file) != 0) return 2;
    for (int i = 0; i < novr; i++) pm_set_var(ovr_k[i], ovr_v[i], 0);
    return pm_run_target(target ? target : pm_rules[0].target);
}
