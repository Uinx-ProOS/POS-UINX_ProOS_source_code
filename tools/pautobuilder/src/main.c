#include <stdio.h>
#include <string.h>
#include "pab.h"

int main(int argc, char **argv) {
    if (argc >= 2 && (strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-V") == 0)) {
        puts("GNU Autotools compatible pautobuilder (ProOS Toolchain) 0.5.0-x64-gnu");
        return 0;
    }
    if (argc >= 2 && (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0)) {
        puts("Usage: pautobuilder [options] ...");
        puts("  --help, -h       Display this help and exit");
        puts("  --version, -V    Output version information and exit");
        return 0;
    }
    const char *subcmd = NULL, *dir = NULL, *target = NULL, *mode = NULL;
    int dry = 0, clean = 0, rec = 0;
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--target=", 9) == 0) target = argv[i] + 9;
        else if (strncmp(argv[i], "--mode=", 7) == 0) mode = argv[i] + 7;
        else if (strcmp(argv[i], "--dry-run") == 0 || strcmp(argv[i], "-n") == 0) dry = 1;
        else if (strcmp(argv[i], "--clean") == 0) clean = 1;
        else if (strcmp(argv[i], "--recursive") == 0 || strcmp(argv[i], "-r") == 0) rec = 1;
        else if (!subcmd && (strcmp(argv[i], "autoscan") == 0 || strcmp(argv[i], "autoconf") == 0 ||
                             strcmp(argv[i], "automake") == 0 || strcmp(argv[i], "autoreconf") == 0 ||
                             strcmp(argv[i], "configure") == 0)) subcmd = argv[i];
        else if (!dir) dir = argv[i];
        else if (!target) target = argv[i];
    }
    if (!dir) dir = ".";
    if (!target) target = "uinx-pro-pelf";
    if (subcmd) {
        if (strcmp(subcmd, "autoscan") == 0) return pab_autoscan(dir);
        if (strcmp(subcmd, "autoconf") == 0) return pab_autoconf(dir, target);
        if (strcmp(subcmd, "automake") == 0) return pab_automake(dir, target);
        if (strcmp(subcmd, "configure") == 0) return pab_configure(dir, target);
        if (strcmp(subcmd, "autoreconf") == 0) return pab_autoscan(dir) || pab_autoconf(dir, target) || pab_automake(dir, target);
    }
    int n = pab_build_dir(dir, target, mode, dry, clean, rec);
    if (n < 0) return 1;
    printf("pautobuilder: done (%d action(s)).\n", n);
    return 0;
}
