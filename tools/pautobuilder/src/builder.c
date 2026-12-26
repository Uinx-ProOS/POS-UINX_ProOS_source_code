#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include "pab.h"

int pab_build_dir(const char *dir, const char *target, const char *mode, int dry, int clean, int rec) {
    char path[512], cmd[1024];
    if (!clean) {
        snprintf(path, sizeof(path), "%s/ProOS.pmk", dir);
        if (pab_exists(path)) {
            snprintf(cmd, sizeof(cmd), "pmake -C '%s' -f ProOS.pmk%s", dir, dry ? " -n" : "");
            return pab_run_cmd(cmd, 0) == 0 ? 1 : -1;
        }
    }
    DIR *d = opendir(dir);
    if (!d) { fprintf(stderr, "pautobuilder: cannot open '%s'\n", dir); return -1; }
    struct dirent *de; int built = 0;
    while ((de = readdir(d))) {
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) continue;
        snprintf(path, sizeof(path), "%s/%s", dir, de->d_name);
        struct stat st; if (stat(path, &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            if (rec) { int r = pab_build_dir(path, target, mode, dry, clean, rec); if (r < 0) { closedir(d); return -1; } built += r; }
            continue;
        }
        if (clean) {
            if (pab_has_ext(de->d_name, ".pelf") || pab_has_ext(de->d_name, ".o") || pab_has_ext(de->d_name, ".elf")) {
                snprintf(cmd, sizeof(cmd), "rm -f '%s'", path);
                if (pab_run_cmd(cmd, dry) != 0) { closedir(d); return -1; }
                built++;
            }
            continue;
        }
        char base[256], mflag[64] = ""; snprintf(base, sizeof(base), "%s", de->d_name);
        if (mode) snprintf(mflag, sizeof(mflag), " --mode=%s", mode);
        if (pab_has_ext(de->d_name, ".c")) {
            base[strlen(base) - 2] = '\0';
            snprintf(cmd, sizeof(cmd), "pcc --target=%s%s '%s' '%s/%s.pelf'", target, mflag, path, dir, base);
        } else if (pab_has_ext(de->d_name, ".asm")) {
            base[strlen(base) - 4] = '\0';
            snprintf(cmd, sizeof(cmd), "pas --target=%s%s '%s' '%s/%s.pelf'", target, mflag, path, dir, base);
        } else continue;
        if (pab_run_cmd(cmd, dry) != 0) { closedir(d); return -1; }
        built++;
    }
    closedir(d);
    return built;
}
