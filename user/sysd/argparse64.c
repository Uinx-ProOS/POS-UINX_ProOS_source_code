#include "sysd/argparse64.h"
#include <string.h>

int argparse64_has_flag(int argc, const char **argv, const char *flag) {
    if (!argv || !flag) return 0;
    for (int i = 1; i < argc; i++) {
        if (argv[i] && strcmp(argv[i], flag) == 0) return 1;
    }
    return 0;
}

const char *argparse64_get_opt(int argc, const char **argv, const char *opt) {
    if (!argv || !opt) return NULL;
    size_t olen = strlen(opt);
    for (int i = 1; i < argc; i++) {
        if (!argv[i]) continue;
        if (strcmp(argv[i], opt) == 0 && i + 1 < argc) return argv[i + 1];
        if (strncmp(argv[i], opt, olen) == 0 && argv[i][olen] == '=') return argv[i] + olen + 1;
    }
    return NULL;
}
