#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "pbug.h"

static int has_call(const char *s, const char *fn) {
    size_t len = strlen(fn);
    const char *p = s;
    while ((p = strstr(p, fn)) != NULL) {
        int left_ok = (p == s) || (!isalnum((unsigned char)p[-1]) && p[-1] != '_');
        int right_ok = (p[len] == '(');
        if (left_ok && right_ok) return 1;
        p += len;
    }
    return 0;
}

static void strip_line(const char *in, char *out, int *in_block) {
    int in_str = 0, in_chr = 0;
    size_t j = 0;
    for (size_t i = 0; in[i]; i++) {
        if (*in_block) {
            if (in[i] == '*' && in[i + 1] == '/') { *in_block = 0; i++; }
            continue;
        }
        if (in_str) {
            if (in[i] == '\\' && in[i + 1]) { i++; continue; }
            if (in[i] == '"') in_str = 0;
            continue;
        }
        if (in_chr) {
            if (in[i] == '\\' && in[i + 1]) { i++; continue; }
            if (in[i] == '\'') in_chr = 0;
            continue;
        }
        if (in[i] == '/' && in[i + 1] == '/') break;
        if (in[i] == '/' && in[i + 1] == '*') { *in_block = 1; i++; continue; }
        if (in[i] == '"') { in_str = 1; continue; }
        if (in[i] == '\'') { in_chr = 1; continue; }
        out[j++] = in[i];
    }
    out[j] = '\0';
}

void pbug_scan_c(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;
    g_stats.files_scanned++;

    char line[1024], code[1024];
    int lineno = 0, in_block = 0;
    int brace = 0, paren = 0, bracket = 0;
    int fopen_cnt = 0, fclose_cnt = 0;
    int opendir_cnt = 0, closedir_cnt = 0;
    int strtok_cnt = 0;

    while (fgets(line, sizeof(line), f)) {
        lineno++;
        g_stats.lines_scanned++;
        strip_line(line, code, &in_block);

        for (size_t i = 0; code[i]; i++) {
            if (code[i] == '{') brace++;
            else if (code[i] == '}') brace--;
            else if (code[i] == '(') paren++;
            else if (code[i] == ')') paren--;
            else if (code[i] == '[') bracket++;
            else if (code[i] == ']') bracket--;
        }

        if (has_call(code, "gets"))
            pbug_report(SEV_ERROR, path, lineno, "unsafe-gets", "gets() is unsafe, use fgets()");
        if (has_call(code, "strcpy"))
            pbug_report(SEV_WARN, path, lineno, "unsafe-strcpy", "consider snprintf() or strncpy()");
        if (has_call(code, "strcat"))
            pbug_report(SEV_WARN, path, lineno, "unsafe-strcat", "consider strncat() or snprintf()");
        if (has_call(code, "sprintf"))
            pbug_report(SEV_WARN, path, lineno, "unsafe-sprintf", "prefer snprintf() to prevent overflow");
        if (has_call(code, "system"))
            pbug_report(SEV_INFO, path, lineno, "shell-exec", "system() invokes shell; validate inputs");
        if (has_call(code, "strtok")) {
            strtok_cnt++;
            if (strtok_cnt >= 2)
                pbug_report(SEV_WARN, path, lineno, "nested-strtok", "multiple strtok() calls; use strtok_r()");
        }
        if (has_call(code, "fopen")) fopen_cnt++;
        if (has_call(code, "fclose")) fclose_cnt++;
        if (has_call(code, "opendir")) opendir_cnt++;
        if (has_call(code, "closedir")) closedir_cnt++;
    }
    fclose(f);

    if (brace != 0) pbug_report(SEV_ERROR, path, 0, "brace-mismatch", "unbalanced '{' / '}'");
    if (paren != 0) pbug_report(SEV_ERROR, path, 0, "paren-mismatch", "unbalanced '(' / ')'");
    if (bracket != 0) pbug_report(SEV_ERROR, path, 0, "bracket-mismatch", "unbalanced '[' / ']'");
    if (fopen_cnt > fclose_cnt) pbug_report(SEV_WARN, path, 0, "leak-file", "more fopen() than fclose() calls");
    if (opendir_cnt > closedir_cnt) pbug_report(SEV_WARN, path, 0, "leak-dir", "more opendir() than closedir() calls");
}
