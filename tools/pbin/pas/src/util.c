#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pas.h"

static const RegDef REGS[] = {
    {"al",0,1}, {"cl",1,1}, {"dl",2,1}, {"bl",3,1},
    {"ah",4,1}, {"ch",5,1}, {"dh",6,1}, {"bh",7,1},
    {"ax",0,2}, {"cx",1,2}, {"dx",2,2}, {"bx",3,2},
    {"sp",4,2}, {"bp",5,2}, {"si",6,2}, {"di",7,2},
    {"eax",0,4}, {"ecx",1,4}, {"edx",2,4}, {"ebx",3,4},
    {"esp",4,4}, {"ebp",5,4}, {"esi",6,4}, {"edi",7,4},
    {NULL,0,0}
};

void die(const char *msg) {
    fprintf(stderr, "pas: line %d: %s\n", g_asm.line_no, msg);
    exit(1);
}

int str_eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

char *trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    char *e = s + strlen(s);
    while (e > s && isspace((unsigned char)*(e - 1))) *(--e) = '\0';
    return s;
}

const RegDef *find_reg(const char *s) {
    for (int i = 0; REGS[i].name != NULL; i++) {
        if (str_eq_ci(s, REGS[i].name)) return &REGS[i];
    }
    return NULL;
}
