#ifndef PMAKE_H
#define PMAKE_H

#include <stddef.h>
#include <sys/types.h>

#define MAX_RULES 128
#define MAX_CMDS  24
#define MAX_VARS  64
#define MAX_PHONY 32

typedef struct { char k[64], v[512]; } PmVar;
typedef struct {
    char target[128], deps[512];
    char cmds[MAX_CMDS][512];
    int ncmds, phony, is_pattern;
} PmRule;

extern PmVar pm_vars[MAX_VARS];
extern int pm_nvars;
extern PmRule pm_rules[MAX_RULES];
extern int pm_nrules;
extern char pm_phony[MAX_PHONY][64];
extern int pm_nphony;
extern int opt_dry, opt_force, opt_silent, opt_keep;

char *pm_trim(char *s);
const char *pm_get_var(const char *k);
void pm_set_var(const char *k, const char *v, int mode);
void pm_expand(const char *in, char *out, size_t max, const char *tgt, const char *deps, const char *stem);
int pm_is_phony(const char *t);
PmRule *pm_find_rule(const char *t);
PmRule *pm_match_pattern(const char *t, char *stem_out, size_t max);
int pm_parse_file(const char *path);
int pm_run_target(const char *t);

#endif
