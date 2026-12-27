#include "../include/pjson.h"

int pjson_count_tokens(const char *s) {
    int count = 0;
    while (s && *s) {
        while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') s++;
        if (!*s) break;
        if (*s == '{' || *s == '}' || *s == '[' || *s == ']' || *s == ':' || *s == ',') {
            count++; s++;
        } else if (*s == '"') {
            s++;
            while (*s && *s != '"') { if (*s == '\\' && s[1]) s++; s++; }
            if (*s != '"') return -1;
            s++; count++;
        } else if ((*s >= '0' && *s <= '9') || *s == '-') {
            s++;
            while ((*s >= '0' && *s <= '9') || *s == '.' || *s == 'e' || *s == 'E' || *s == '+' || *s == '-') s++;
            count++;
        } else if (*s == 't' && s[1] == 'r' && s[2] == 'u' && s[3] == 'e') { s += 4; count++; }
        else if (*s == 'f' && s[1] == 'a' && s[2] == 'l' && s[3] == 's' && s[4] == 'e') { s += 5; count++; }
        else if (*s == 'n' && s[1] == 'u' && s[2] == 'l' && s[3] == 'l') { s += 4; count++; }
        else { return -1; }
    }
    return count;
}
