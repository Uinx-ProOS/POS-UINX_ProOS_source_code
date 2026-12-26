#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "pmake.h"

PmVar pm_vars[MAX_VARS];
int pm_nvars = 0;

char *pm_trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    return s;
}

const char *pm_get_var(const char *k) {
    for (int i = pm_nvars - 1; i >= 0; i--)
        if (strcmp(pm_vars[i].k, k) == 0) return pm_vars[i].v;
    const char *env = getenv(k);
    return env ? env : "";
}

void pm_set_var(const char *k, const char *v, int mode) {
    for (int i = 0; i < pm_nvars; i++) {
        if (strcmp(pm_vars[i].k, k) == 0) {
            if (mode == 1) return; /* ?= */
            if (mode == 2) {       /* += */
                size_t len = strlen(pm_vars[i].v);
                if (len > 0 && len + 1 < sizeof(pm_vars[i].v)) { pm_vars[i].v[len++] = ' '; pm_vars[i].v[len] = '\0'; }
                strncat(pm_vars[i].v, v, sizeof(pm_vars[i].v) - len - 1);
                return;
            }
            snprintf(pm_vars[i].v, sizeof(pm_vars[i].v), "%s", v);
            return;
        }
    }
    if (pm_nvars >= MAX_VARS) return;
    snprintf(pm_vars[pm_nvars].k, sizeof(pm_vars[pm_nvars].k), "%s", k);
    snprintf(pm_vars[pm_nvars].v, sizeof(pm_vars[pm_nvars].v), "%s", v);
    pm_nvars++;
}

void pm_expand(const char *in, char *out, size_t max, const char *tgt, const char *deps, const char *stem) {
    size_t j = 0;
    for (size_t i = 0; in[i] && j + 1 < max; ) {
        if (in[i] == '$' && in[i + 1] == '@') {
            i += 2; for (const char *s = tgt ? tgt : ""; *s && j + 1 < max; ) out[j++] = *s++;
        } else if (in[i] == '$' && in[i + 1] == '*') {
            i += 2; for (const char *s = stem ? stem : ""; *s && j + 1 < max; ) out[j++] = *s++;
        } else if (in[i] == '$' && in[i + 1] == '^') {
            i += 2; for (const char *s = deps ? deps : ""; *s && j + 1 < max; ) out[j++] = *s++;
        } else if (in[i] == '$' && in[i + 1] == '<') {
            i += 2; const char *s = deps ? deps : "";
            while (*s && isspace((unsigned char)*s)) s++;
            while (*s && !isspace((unsigned char)*s) && j + 1 < max) out[j++] = *s++;
        } else if (in[i] == '$' && in[i + 1] == '(') {
            i += 2; char k[64]; size_t ki = 0;
            while (in[i] && in[i] != ')' && ki + 1 < sizeof(k)) k[ki++] = in[i++];
            k[ki] = '\0'; if (in[i] == ')') i++;
            for (const char *v = pm_get_var(k); *v && j + 1 < max; ) out[j++] = *v++;
        } else out[j++] = in[i++];
    }
    out[j] = '\0';
}
