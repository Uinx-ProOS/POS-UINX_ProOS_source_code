#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "pmake.h"

int opt_dry = 0, opt_force = 0, opt_silent = 0, opt_keep = 0;

static time_t mtime(const char *p) {
    struct stat st; return stat(p, &st) == 0 ? st.st_mtime : 0;
}

static void subst_stem(const char *in, const char *stem, char *out, size_t max) {
    size_t j = 0;
    for (size_t i = 0; in[i] && j + 1 < max; i++) {
        if (in[i] == '%') { for (const char *s = stem; *s && j + 1 < max; ) out[j++] = *s++; }
        else out[j++] = in[i];
    }
    out[j] = '\0';
}

int pm_run_target(const char *t) {
    char stem[128] = "";
    PmRule *r = pm_find_rule(t);
    if (!r) r = pm_match_pattern(t, stem, sizeof(stem));
    if (!r) return mtime(t) > 0 ? 0 : (fprintf(stderr, "pmake: no rule for '%s'\n", t), 1);

    char deps_sub[512];
    subst_stem(r->deps, stem, deps_sub, sizeof(deps_sub));
    char deps_exp[512];
    pm_expand(deps_sub, deps_exp, sizeof(deps_exp), t, "", stem);
    char deps_copy[512];
    snprintf(deps_copy, sizeof(deps_copy), "%s", deps_exp);

    time_t tgt_t = mtime(t);
    int need = (opt_force || r->phony || pm_is_phony(t) || tgt_t == 0 || deps_exp[0] == '\0');
    int rc = 0;
    char *save = NULL;
    for (char *tok = strtok_r(deps_copy, " \t", &save); tok; tok = strtok_r(NULL, " \t", &save)) {
        if (pm_run_target(tok) != 0) { if (!opt_keep) return 1; rc = 1; }
        if (mtime(tok) > tgt_t) need = 1;
    }
    if (!need) return rc;

    for (int i = 0; i < r->ncmds; i++) {
        char cmd[512];
        pm_expand(r->cmds[i], cmd, sizeof(cmd), t, deps_exp, stem);
        int silent = opt_silent, ignore = 0;
        const char *run = cmd;
        while (*run == '@' || *run == '-') { if (*run == '@') silent = 1; else ignore = 1; run++; }
        if (!silent || opt_dry) printf("%s\n", run);
        if (!opt_dry && system(run) != 0) {
            if (!ignore) {
                fprintf(stderr, "pmake: failed: %s\n", run);
                if (!opt_keep) return 1;
                rc = 1;
            }
        }
    }
    return rc;
}
