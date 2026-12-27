#include "../include/pglob.h"

int pglob_match(const char *pattern, const char *text) {
    const char *star = 0, *ss = text;
    while (*text) {
        if (*pattern == '?' || *pattern == *text) { pattern++; text++; }
        else if (*pattern == '*') { star = pattern++; ss = text; }
        else if (star) { pattern = star + 1; text = ++ss; }
        else return 0;
    }
    while (*pattern == '*') pattern++;
    return *pattern == '\0';
}
