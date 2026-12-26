#include "utils2/grep_core.h"
#include <ctype.h>
#include <string.h>

static int eq_ch(char a, char b, int icase) {
    if (!icase) return a == b;
    return tolower((unsigned char)a) == tolower((unsigned char)b);
}

int grep_match_line(const char *line, const char *pattern, int icase) {
    if (!line || !pattern) return 0;
    size_t pl = strlen(pattern);
    if (pl == 0) return 1;
    size_t ll = strlen(line);
    if (pl > ll) return 0;
    for (size_t i = 0; i <= ll - pl; i++) {
        size_t j = 0;
        while (j < pl && eq_ch(line[i + j], pattern[j], icase)) j++;
        if (j == pl) return 1;
    }
    return 0;
}

int grep_count_lines(const char *text, const char *pattern, int icase) {
    if (!text || !pattern) return 0;
    int matches = 0;
    char buf[256];
    const char *p = text;
    while (*p) {
        size_t n = 0;
        while (*p && *p != '\n' && n < sizeof(buf) - 1u) buf[n++] = *p++;
        if (*p == '\n') p++;
        buf[n] = '\0';
        if (grep_match_line(buf, pattern, icase)) matches++;
    }
    return matches;
}
