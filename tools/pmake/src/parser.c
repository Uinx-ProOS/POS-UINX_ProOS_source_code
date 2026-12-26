#include <stdio.h>
#include <string.h>
#include "pmake.h"

PmRule pm_rules[MAX_RULES];
int pm_nrules = 0;
char pm_phony[MAX_PHONY][64];
int pm_nphony = 0;

int pm_is_phony(const char *t) {
    for (int i = 0; i < pm_nphony; i++)
        if (strcmp(pm_phony[i], t) == 0) return 1;
    return 0;
}

PmRule *pm_find_rule(const char *t) {
    for (int i = 0; i < pm_nrules; i++)
        if (!pm_rules[i].is_pattern && strcmp(pm_rules[i].target, t) == 0) return &pm_rules[i];
    return NULL;
}

PmRule *pm_match_pattern(const char *t, char *stem_out, size_t max) {
    for (int i = 0; i < pm_nrules; i++) {
        if (!pm_rules[i].is_pattern) continue;
        const char *pct = strchr(pm_rules[i].target, '%');
        if (!pct) continue;
        size_t pre = (size_t)(pct - pm_rules[i].target);
        const char *suf = pct + 1;
        size_t slen = strlen(suf), tlen = strlen(t);
        if (tlen >= pre + slen && strncmp(t, pm_rules[i].target, pre) == 0 &&
            strcmp(t + tlen - slen, suf) == 0) {
            size_t stlen = tlen - pre - slen;
            if (stlen >= max) stlen = max - 1;
            memcpy(stem_out, t + pre, stlen);
            stem_out[stlen] = '\0';
            return &pm_rules[i];
        }
    }
    return NULL;
}

int pm_parse_file(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { fprintf(stderr, "pmake: cannot open '%s'\n", path); return 1; }
    char raw[512], line[1024];
    PmRule *cur = NULL;
    while (fgets(raw, sizeof(raw), f)) {
        size_t n = strlen(raw);
        while (n > 0 && (raw[n - 1] == '\n' || raw[n - 1] == '\r')) raw[--n] = '\0';
        snprintf(line, sizeof(line), "%s", raw);
        while (n > 0 && raw[n - 1] == '\\') {
            line[n - 1] = ' ';
            if (!fgets(raw, sizeof(raw), f)) break;
            size_t rn = strlen(raw);
            while (rn > 0 && (raw[rn - 1] == '\n' || raw[rn - 1] == '\r')) raw[--rn] = '\0';
            strncat(line, pm_trim(raw), sizeof(line) - strlen(line) - 1);
            n = strlen(line);
        }
        if (line[0] == '\0' || line[0] == '#') continue;
        if (line[0] == '\t') {
            if (cur && cur->ncmds < MAX_CMDS)
                snprintf(cur->cmds[cur->ncmds++], 512, "%.511s", line + 1);
            continue;
        }
        char *eq = strchr(line, '='), *col = strchr(line, ':');
        if (eq && (!col || eq < col || (col + 1 == eq))) {
            int mode = 0;
            if (eq > line && eq[-1] == '?') { mode = 1; eq[-1] = '\0'; }
            else if (eq > line && eq[-1] == '+') { mode = 2; eq[-1] = '\0'; }
            else if (eq > line && eq[-1] == ':') { mode = 3; eq[-1] = '\0'; }
            *eq = '\0';
            char *k = pm_trim(line), *v = pm_trim(eq + 1);
            if (mode == 3) {
                char exp[512]; pm_expand(v, exp, sizeof(exp), "", "", "");
                pm_set_var(k, exp, 0);
            } else {
                pm_set_var(k, v, mode);
            }
            cur = NULL;
        } else if (col && pm_nrules < MAX_RULES) {
            *col = '\0';
            char *tname = pm_trim(line), *dstr = pm_trim(col + 1);
            if (strcmp(tname, ".PHONY") == 0) {
                char copy[512]; snprintf(copy, sizeof(copy), "%s", dstr);
                char *save = NULL;
                for (char *tok = strtok_r(copy, " \t", &save); tok && pm_nphony < MAX_PHONY; tok = strtok_r(NULL, " \t", &save))
                    snprintf(pm_phony[pm_nphony++], 64, "%s", tok);
                cur = NULL; continue;
            }
            cur = &pm_rules[pm_nrules++];
            cur->ncmds = 0;
            cur->phony = pm_is_phony(tname);
            cur->is_pattern = (strchr(tname, '%') != NULL);
            snprintf(cur->target, sizeof(cur->target), "%s", tname);
            snprintf(cur->deps, sizeof(cur->deps), "%s", dstr);
        }
    }
    fclose(f);
    return pm_nrules > 0 ? 0 : 1;
}
