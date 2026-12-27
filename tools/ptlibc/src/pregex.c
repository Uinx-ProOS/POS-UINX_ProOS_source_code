#include "../include/pregex.h"

static int match_here(const char *re, const char *txt);

static int match_star(char c, const char *re, const char *txt) {
    do {
        if (match_here(re, txt)) return 1;
    } while (*txt != '\0' && (*txt++ == c || c == '.'));
    return 0;
}

static int match_plus(char c, const char *re, const char *txt) {
    while (*txt != '\0' && (*txt++ == c || c == '.')) {
        if (match_here(re, txt)) return 1;
    }
    return 0;
}

static int match_here(const char *re, const char *txt) {
    if (re[0] == '\0') return 1;
    if (re[1] == '*') return match_star(re[0], re + 2, txt);
    if (re[1] == '+') return match_plus(re[0], re + 2, txt);
    if (re[1] == '?') {
        if (*txt != '\0' && (re[0] == '.' || re[0] == *txt)) {
            if (match_here(re + 2, txt + 1)) return 1;
        }
        return match_here(re + 2, txt);
    }
    if (re[0] == '$' && re[1] == '\0') return *txt == '\0';
    if (*txt != '\0' && (re[0] == '.' || re[0] == *txt)) {
        return match_here(re + 1, txt + 1);
    }
    return 0;
}

int pregex_match(const char *pattern, const char *text) {
    if (!pattern || !text) return 0;
    if (pattern[0] == '^') return match_here(pattern + 1, text);
    do {
        if (match_here(pattern, text)) return 1;
    } while (*text++ != '\0');
    return 0;
}
