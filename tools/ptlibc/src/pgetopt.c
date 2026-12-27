#include "../include/pgetopt.h"

void pgetopt_init(pgetopt_t *g) {
    g->optind = 1;
    g->optarg = 0;
    g->optopt = 0;
}

int pgetopt_next(pgetopt_t *g, int argc, char *const argv[], const char *optstring) {
    if (!g || !argv || !optstring) return -1;
    g->optarg = 0;
    if (g->optind >= argc) return -1;
    const char *arg = argv[g->optind];
    if (!arg || arg[0] != '-' || arg[1] == '\0') return -1;
    if (arg[1] == '-' && arg[2] == '\0') { g->optind++; return -1; }

    char c = arg[1];
    g->optopt = c;
    const char *spec = optstring;
    while (*spec && *spec != c) spec++;
    if (*spec == '\0') { g->optind++; return '?'; }

    if (spec[1] == ':') {
        if (arg[2] != '\0') {
            g->optarg = arg + 2;
            g->optind++;
        } else if (g->optind + 1 < argc) {
            g->optarg = argv[g->optind + 1];
            g->optind += 2;
        } else {
            g->optind++;
            return '?';
        }
    } else {
        g->optind++;
    }
    return (int)c;
}
