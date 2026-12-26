#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "pcc.h"
#include "lexer.h"

static const char *p;
static int cur_line;

void lex_init(const char *src) { p = src; cur_line = 1; }

static void skip_ws_and_comments(void) {
    for (;;) {
        while (*p && isspace((unsigned char)*p)) {
            if (*p == '\n') cur_line++;
            p++;
        }
        if (p[0] == '/' && p[1] == '/') {
            while (*p && *p != '\n') p++;
            continue;
        }
        if (p[0] == '/' && p[1] == '*') {
            p += 2;
            while (*p && !(p[0] == '*' && p[1] == '/')) {
                if (*p == '\n') cur_line++;
                p++;
            }
            if (*p) p += 2;
            continue;
        }
        break;
    }
}

Token lex_next(void) {
    skip_ws_and_comments();
    Token tok;
    memset(&tok, 0, sizeof(tok));
    tok.line = cur_line;

    if (*p == '\0') { tok.kind = TOK_EOF; return tok; }

    if (isalpha((unsigned char)*p) || *p == '_') {
        int n = 0;
        while ((isalnum((unsigned char)*p) || *p == '_') && n < 127)
            tok.text[n++] = *p++;
        tok.text[n] = '\0';
        if (strcmp(tok.text, "int") == 0)           tok.kind = TOK_INT_KW;
        else if (strcmp(tok.text, "char") == 0)     tok.kind = TOK_CHAR_KW;
        else if (strcmp(tok.text, "short") == 0)    tok.kind = TOK_SHORT_KW;
        else if (strcmp(tok.text, "long") == 0)     tok.kind = TOK_LONG_KW;
        else if (strcmp(tok.text, "void") == 0)     tok.kind = TOK_VOID_KW;
        else if (strcmp(tok.text, "unsigned") == 0) tok.kind = TOK_UNSIGNED_KW;
        else if (strcmp(tok.text, "signed") == 0)   tok.kind = TOK_SIGNED_KW;
        else if (strcmp(tok.text, "const") == 0)    tok.kind = TOK_CONST_KW;
        else if (strcmp(tok.text, "static") == 0)   tok.kind = TOK_STATIC_KW;
        else if (strcmp(tok.text, "extern") == 0)   tok.kind = TOK_EXTERN_KW;
        else if (strcmp(tok.text, "typedef") == 0)  tok.kind = TOK_TYPEDEF_KW;
        else if (strcmp(tok.text, "struct") == 0)   tok.kind = TOK_STRUCT_KW;
        else if (strcmp(tok.text, "union") == 0)    tok.kind = TOK_UNION_KW;
        else if (strcmp(tok.text, "enum") == 0)     tok.kind = TOK_ENUM_KW;
        else if (strcmp(tok.text, "sizeof") == 0)   tok.kind = TOK_SIZEOF_KW;
        else if (strcmp(tok.text, "return") == 0)   tok.kind = TOK_RETURN_KW;
        else if (strcmp(tok.text, "if") == 0)       tok.kind = TOK_IF_KW;
        else if (strcmp(tok.text, "else") == 0)     tok.kind = TOK_ELSE_KW;
        else if (strcmp(tok.text, "while") == 0)    tok.kind = TOK_WHILE_KW;
        else if (strcmp(tok.text, "do") == 0)       tok.kind = TOK_DO_KW;
        else if (strcmp(tok.text, "for") == 0)      tok.kind = TOK_FOR_KW;
        else if (strcmp(tok.text, "switch") == 0)   tok.kind = TOK_SWITCH_KW;
        else if (strcmp(tok.text, "case") == 0)     tok.kind = TOK_CASE_KW;
        else if (strcmp(tok.text, "default") == 0)  tok.kind = TOK_DEFAULT_KW;
        else if (strcmp(tok.text, "asm") == 0)      tok.kind = TOK_ASM_KW;
        else if (strcmp(tok.text, "break") == 0)    tok.kind = TOK_BREAK_KW;
        else if (strcmp(tok.text, "continue") == 0) tok.kind = TOK_CONTINUE_KW;
        else tok.kind = TOK_IDENT;
        return tok;
    }

    if (*p == '\'' && p[1] != '\0') {
        if (p[1] == '\\' && p[2] != '\0' && p[3] == '\'') {
            char esc = p[2];
            if (esc == 'n') tok.num = '\n';
            else if (esc == 'r') tok.num = '\r';
            else if (esc == 't') tok.num = '\t';
            else if (esc == '0') tok.num = '\0';
            else tok.num = (unsigned char)esc;
            p += 4;
            tok.kind = TOK_NUM;
            return tok;
        }
        if (p[2] == '\'') {
            tok.num = (unsigned char)p[1];
            p += 3;
            tok.kind = TOK_NUM;
            return tok;
        }
    }

    if (isdigit((unsigned char)*p)) {
        char *end = NULL;
        tok.num = (long)strtoul(p, &end, 0);
        p = end;
        while (*p == 'u' || *p == 'U' || *p == 'l' || *p == 'L') p++;
        tok.kind = TOK_NUM;
        return tok;
    }

    if (*p == '"') {
        p++;
        int n = 0;
        while (*p && *p != '"' && n < 127) {
            if (*p == '\\' && p[1] != '\0') {
                tok.text[n++] = *p++;
                if (n < 127) tok.text[n++] = *p++;
            } else {
                tok.text[n++] = *p++;
            }
        }
        tok.text[n] = '\0';
        if (*p != '"') die(cur_line, "unterminated string literal");
        p++;
        tok.kind = TOK_STR;
        return tok;
    }

    if (p[0] == '-' && p[1] == '>') { p += 2; tok.kind = TOK_ARROW;      return tok; }
    if (p[0] == '&' && p[1] == '&') { p += 2; tok.kind = TOK_AMPAMP;     return tok; }
    if (p[0] == '|' && p[1] == '|') { p += 2; tok.kind = TOK_PIPEPIPE;   return tok; }
    if (p[0] == '<' && p[1] == '<') { p += 2; tok.kind = TOK_SHL;        return tok; }
    if (p[0] == '>' && p[1] == '>') { p += 2; tok.kind = TOK_SHR;        return tok; }
    if (p[0] == '=' && p[1] == '=') { p += 2; tok.kind = TOK_EQEQ;       return tok; }
    if (p[0] == '!' && p[1] == '=') { p += 2; tok.kind = TOK_NEQ;        return tok; }
    if (p[0] == '<' && p[1] == '=') { p += 2; tok.kind = TOK_LE;         return tok; }
    if (p[0] == '>' && p[1] == '=') { p += 2; tok.kind = TOK_GE;         return tok; }
    if (p[0] == '+' && p[1] == '+') { p += 2; tok.kind = TOK_PLUSPLUS;   return tok; }
    if (p[0] == '-' && p[1] == '-') { p += 2; tok.kind = TOK_MINUSMINUS; return tok; }
    if (p[0] == '+' && p[1] == '=') { p += 2; tok.kind = TOK_PLUSEQ;     return tok; }
    if (p[0] == '-' && p[1] == '=') { p += 2; tok.kind = TOK_MINUSEQ;    return tok; }

    char c = *p++;
    switch (c) {
        case '(': tok.kind = TOK_LPAREN;   return tok;
        case ')': tok.kind = TOK_RPAREN;   return tok;
        case '[': tok.kind = TOK_LBRACKET; return tok;
        case ']': tok.kind = TOK_RBRACKET; return tok;
        case '{': tok.kind = TOK_LBRACE;   return tok;
        case '}': tok.kind = TOK_RBRACE;   return tok;
        case ';': tok.kind = TOK_SEMI;     return tok;
        case ',': tok.kind = TOK_COMMA;    return tok;
        case ':': tok.kind = TOK_COLON;    return tok;
        case '.': tok.kind = TOK_DOT;      return tok;
        case '=': tok.kind = TOK_EQ;       return tok;
        case '+': tok.kind = TOK_PLUS;     return tok;
        case '-': tok.kind = TOK_MINUS;    return tok;
        case '*': tok.kind = TOK_STAR;     return tok;
        case '/': tok.kind = TOK_SLASH;    return tok;
        case '%': tok.kind = TOK_PERCENT;  return tok;
        case '&': tok.kind = TOK_AMP;      return tok;
        case '|': tok.kind = TOK_PIPE;     return tok;
        case '^': tok.kind = TOK_CARET;    return tok;
        case '~': tok.kind = TOK_TILDE;    return tok;
        case '<': tok.kind = TOK_LT;       return tok;
        case '>': tok.kind = TOK_GT;       return tok;
        case '!': tok.kind = TOK_BANG;     return tok;
        default:  die(cur_line, "unexpected character");
    }
    return tok;
}
